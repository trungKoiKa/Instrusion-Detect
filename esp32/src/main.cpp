#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <vector>
#include "pins.h"
#include "secrets.h"
#include "oled.h"

// Kieu den va coi (docs/mqtt.md). LINK_LOST VA SHORT_BEEP do ESP32 tu bat khi mat Pi
enum class Light
{
    GREEN,
    RED,
    RED_BLINK,
    YELLOW,
    YELLOW_BLINK,
    LINK_LOST
};

enum class Buzzer
{
    OFF,
    ON,
    SLOW,
    SHORT_BEEP
};

Light currentLight = Light::GREEN;
Buzzer currentBuzzer = Buzzer::OFF;

const uint32_t BLINK_HALF_MS = 500;   // den nhay: 0.5 s sang, 0.5 s tat
const uint32_t SLOW_PERIOD_MS = 2000; // coi "slow": bip 200ms moi 2s
const uint32_t SLOW_ON_MS = 200;
const uint32_t SHORT_PERIOD_MS = 1000; // bip ngan khi mat Pi: 80 ms moi 1s
const uint32_t SHORT_ON_MS = 80;

//----------------MQTT (docs/mqtt.md)--------------
const char *CLIENT_ID = "safecam-alarm01";
const char *TOPIC_STATUS = "safecam/alarm01/status";
const char *TOPIC_STATE = "safecam/cam01/state";
const char *TOPIC_HB = "safecam/cam01/hb";
const char *TOPIC_ACK = "safecam/alarm01/ack";
const uint32_t RECONNECT_MS = 5000;  // thu ket noi lai broker moi 5s
const uint32_t WIFI_RETRY_MS = 15000; // chua vao duoc WiFi sau 15 s thi goi lai WiFi.begin()
const uint32_t HB_TIMEOUT_MS = 6000; // mat 3 nhip hb (2 s/nhip) thi coi la mat Pi
const uint32_t ACK_RESEND_MS = 1000; // gui lai ACK moi 1 s toi khi Pi xac nhan
const uint32_t DEBOUNCE_MS = 50;     // chong doi nut

WiFiClient net;
PubSubClient mqtt(net);
uint32_t lastReconnectMs = 0;

// Dieu Pi yeu cau (doc tu state). Den/coi that su do decideOutputs() chon
Light piLight = Light::GREEN;
Buzzer piBuzzer = Buzzer::OFF;
bool gotHb = false;    // da nhan it nhat 1 nhip hb chua
uint32_t lastHbMs = 0; // luc nhan nhip hb gan nhat

std::vector<String> pending; // ma Pi dang cho ACK (tu state gan nhat)
std::vector<String> ackIds;  // ma da bam nut, cho Pi xac nhan
bool localMute = false;      // da bam nut: tat coi tai cho
uint32_t lastAckSendMs = 0;

bool contains(const std::vector<String> &v, const String &s)
{
    for (const String &x : v)
    {
        if (x == s)
            return true;
    }
    return false;
}
// Doc chuoi light cua Pi; chuoi la tra ve false de giu nguyen den cu
bool parseLight(const String &s, Light &out)
{
    if (s == "green")
    {
        out = Light::GREEN;
        return true;
    }
    if (s == "red")
    {
        out = Light::RED;
        return true;
    }
    if (s == "red_blink")
    {
        out = Light::RED_BLINK;
        return true;
    }
    if (s == "yellow")
    {
        out = Light::YELLOW;
        return true;
    }
    if (s == "yellow_blink")
    {
        out = Light::YELLOW_BLINK;
        return true;
    }
    return false;
}

// Doc chuoi buzzer cua Pi
bool parseBuzzer(const String &s, Buzzer &out)
{
    if (s == "off")
    {
        out = Buzzer::OFF;
        return true;
    }
    if (s == "on")
    {
        out = Buzzer::ON;
        return true;
    }
    if (s == "slow")
    {
        out = Buzzer::SLOW;
        return true;
    }
    return false;
}

void setLeds(bool red, bool yellow, bool green)
{
    digitalWrite(LED_RED, red ? HIGH : LOW);
    digitalWrite(LED_YELLOW, yellow ? HIGH : LOW);
    digitalWrite(LED_GREEN, green ? HIGH : LOW);
}

// Goi moi vong loop: tinh den, coi luc nay phai sang/keu hay khong, khong chan
void updateOutputs()
{
    uint32_t now = millis();

    bool blinkOn = (now / BLINK_HALF_MS) % 2 == 0;

    switch (currentLight)
    {
    case Light::GREEN:
        setLeds(false, false, true);
        break;
    case Light::RED:
        setLeds(true, false, false);
        break;
    case Light::RED_BLINK:
        setLeds(blinkOn, false, false);
        break;
    case Light::YELLOW:
        setLeds(false, true, false);
        break;
    case Light::YELLOW_BLINK:
        setLeds(false, blinkOn, false);
        break;
    case Light::LINK_LOST:
        setLeds(blinkOn, !blinkOn, false);
        break;
        // do vang xen ke
    }
    bool buzz = false;
    switch (currentBuzzer)
    {
    case Buzzer::OFF:
        buzz = false;
        break;
    case Buzzer::ON:
        buzz = true;
        break;
    case Buzzer::SLOW:
        buzz = (now % SLOW_PERIOD_MS) < SLOW_ON_MS;
        break;
    case Buzzer::SHORT_BEEP:
        buzz = (now % SHORT_PERIOD_MS) < SHORT_ON_MS;
        break;
    }
    digitalWrite(BUZZER, buzz ? HIGH : LOW);
}

// Doc ban tin state cua Pi, bat den/coi theo "light", "buzzer"
void handleState(const byte *payload, unsigned int len)
{
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload, len);
    if (err)
    {
        Serial.printf("state hong: %s\n", err.c_str());
        return; // giu nguyen den cu
    }
    String lightStr = doc["light"] | "";
    String buzzerStr = doc["buzzer"] | "";
    Light l;
    Buzzer b;
    if (!parseLight(lightStr, l) || !parseBuzzer(buzzerStr, b))
    {
        Serial.printf("state la: light=%s buzzer=%s\n", lightStr.c_str(), buzzerStr.c_str());
        return; // giu nguyen den cu
    }
    piLight = l; // chi ghi dieu Pi muon; decideOutputs() moi bat den
    piBuzzer = b;
    screenParseState(doc); // OLED: lay ma su kien, khu, seq de hien thi

    pending.clear();
    for (JsonVariantConst v : doc["pending"].as<JsonArrayConst>())
        pending.push_back(v.as<String>());

    // Pi da nhan ACK: bo cac ma co trong "acked" khoi danh sach gui lap
    for (JsonVariantConst v : doc["acked"].as<JsonArrayConst>())
    {
        String id = v.as<String>();
        for (size_t i = 0; i < ackIds.size(); i++)
        {
            if (ackIds[i] == id)
            {
                ackIds.erase(ackIds.begin() + i);
                break;
            }
        }
    }

    // Co su kien moi chua bam nut thi bo tat coi, de coi keu lai
    for (const String &p : pending)
    {
        if (!contains(ackIds, p))
            localMute = false;
    }
    if (pending.empty() && ackIds.empty())
        localMute = false;

    Serial.printf("state seq=%d light=%s buzzer=%s pending=%u cho_xac_nhan=%u\n",
                  doc["seq"] | 0, lightStr.c_str(), buzzerStr.c_str(),
                  (unsigned)pending.size(), (unsigned)ackIds.size());
}

// Thu vien goi ham nay trong mqtt.loop() moi khi co ban tin
void onMessage(char *topic, byte *payload, unsigned int len)
{
    if (strcmp(topic, TOPIC_HB) == 0)
    {
        gotHb = true; // khong can doc noi dung, chi can biet Pi con song
        lastHbMs = millis();
        return;
    }
    if (strcmp(topic, TOPIC_STATE) == 0)
        handleState(payload, len);
}
// Bam nut: tat coi tai cho, nho cac ma dang hien de gui ACK
void onButton()
{
    localMute = true; // ke ca khi mat mang (K5)
    for (const String &p : pending)
    {
        if (!contains(ackIds, p))
            ackIds.push_back(p); // chi xac nhan nhung gi dang hien luc bam
    }
    lastAckSendMs = 0; // gui ngay o vong sau, khong cho 1 giay
    Serial.printf("Bam nut: %u ma cho gui\n", (unsigned)ackIds.size());
}

// SW1 la ACK luc vua nhan; SW4 xem handleSw4(); SW2, SW3 de du phong (docs/mqtt.md).
// Nut tich cuc muc thap
void handleButtons()
{
    static bool lastPressed = false;
    static uint32_t lastChangeMs = 0;
    bool pressed = digitalRead(BTN_ACK) == LOW;
    uint32_t now = millis();
    if (pressed != lastPressed && now - lastChangeMs > DEBOUNCE_MS)
    {
        lastChangeMs = now;
        lastPressed = pressed;
        if (pressed)
            onButton(); // chi tinh luc vua nhan xuong
    }
}

// Gui ACK moi giay toi khi thay ma trong "acked" cua state
void sendAcks()
{
    if (ackIds.empty() || !mqtt.connected())
        return; // mat mang: giu ackIds, co mang lai thi gui (K5)
    uint32_t now = millis();
    if (lastAckSendMs != 0 && now - lastAckSendMs < ACK_RESEND_MS)
        return;
    lastAckSendMs = now;

    JsonDocument doc;
    JsonArray ids = doc["ids"].to<JsonArray>();
    for (const String &id : ackIds)
        ids.add(id);
    char buf[256];
    size_t n = serializeJson(doc, buf, sizeof(buf));
    mqtt.publish(TOPIC_ACK, (const uint8_t *)buf, n, false);
    Serial.printf("Gui ACK: %s\n", buf);
}

// Ten trang thai WiFi de doc log (WiFi.status())
const char *wifiStatusName(wl_status_t st)
{
    switch (st)
    {
    case WL_IDLE_STATUS:
        return "dang ket noi";
    case WL_NO_SSID_AVAIL:
        return "khong thay mang (sai ten, mang 5 GHz hoac qua xa)";
    case WL_CONNECT_FAILED:
        return "ket noi that bai (thuong la sai mat khau)";
    case WL_CONNECTION_LOST:
        return "mat ket noi";
    case WL_DISCONNECTED:
        return "chua ket noi";
    default:
        return "khac";
    }
}

// In 1 lan moi khi WiFi doi trang thai; chua vao duoc thi 5 s in ly do 1 lan
void reportWifi()
{
    static bool lastUp = false;
    static uint32_t lastWaitLogMs = 0;
    wl_status_t st = WiFi.status();
    bool up = st == WL_CONNECTED;
    if (up != lastUp)
    {
        if (up)
            Serial.printf("WiFi OK, IP: %s, song %d dBm, kenh %d\n",
                          WiFi.localIP().toString().c_str(), WiFi.RSSI(), WiFi.channel());
        else
            Serial.println("Mat WiFi");
        lastUp = up;
    }
    uint32_t now = millis();
    if (!up && now - lastWaitLogMs >= 5000)
    {
        lastWaitLogMs = now;
        Serial.printf("WiFi \"%s\": %s (ma %d)\n", WIFI_SSID, wifiStatusName(st), (int)st);
    }
    // Chua vao duoc WiFi sau 15 s thi ngat va goi lai WiFi.begin() (router giu ket noi cu,
    // hotspot bat sau ESP32). Da vao duoc thi dat lai moc thoi gian
    static uint32_t lastBeginMs = 0;
    if (up)
        lastBeginMs = now;
    else if (now - lastBeginMs >= WIFI_RETRY_MS)
    {
        lastBeginMs = now;
        Serial.println("WiFi chua vao duoc sau 15 s, thu ket noi lai");
        WiFi.disconnect();
        WiFi.begin(WIFI_SSID, WIFI_PASS);
    }
}

// Luc khoi dong: quet xem co thay mang trong secrets.h khong, in song va kenh
void scanWifiOnce()
{
    int n = WiFi.scanNetworks();
    bool found = false;
    Serial.printf("Quet WiFi: thay %d mang\n", n);
    for (int i = 0; i < n; i++)
    {
        if (WiFi.SSID(i) == WIFI_SSID)
        {
            found = true;
            Serial.printf("  Thay \"%s\": song %d dBm, kenh %d\n",
                          WIFI_SSID, WiFi.RSSI(i), WiFi.channel(i));
        }
    }
    if (!found)
        Serial.printf("  KHONG thay \"%s\" (sai ten, mang 5 GHz hoac qua xa)\n", WIFI_SSID);
    WiFi.scanDelete();
}

// Goi moi vong loop: chua ket noi thi 5s thu 1 lan, khong chan
void connectMqtt()
{
    if (WiFi.status() != WL_CONNECTED || mqtt.connected())
        return;
    uint32_t now = millis();
    if (lastReconnectMs != 0 && now - lastReconnectMs < RECONNECT_MS)
        return;
    lastReconnectMs = now;

    Serial.print("MQTT dang ket noi...");
    // Di chuc (LWT): ESP32 rot dot ngot thi broker tu gui "offline" (QoS 1, retain)
    if (mqtt.connect(CLIENT_ID, MQTT_USER, MQTT_PASS, TOPIC_STATUS, 1, true, "offline"))
    {
        Serial.println("OK");
        mqtt.publish(TOPIC_STATUS, "online", true); // retain
        mqtt.subscribe(TOPIC_STATE, 1);             // state co retain: dang ky xong la nhan ngay
        mqtt.subscribe(TOPIC_HB, 0);                // hb QoS 0: mat 1 nhip cung khong sao
    }
    else
    {
        // -2: khong toi duoc broker; 4: sai tai khoan/mat khau; 5: khong co quyen
        Serial.printf("loi rc=%d\n", mqtt.state());
    }
}

// Chon den/coi that su bat: theo Pi, hay kieu "mat Pi"
void decideOutputs()
{
    static bool lastLinkOk = true; // de lan dau in "MAT TIN HIEU PI" neu chua co hb
    uint32_t now = millis();
    bool linkOk = mqtt.connected() && gotHb && (now - lastHbMs < HB_TIMEOUT_MS);
    if (linkOk != lastLinkOk)
    {
        Serial.println(linkOk ? "Nghe duoc Pi" : "MAT TIN HIEU PI");
        lastLinkOk = linkOk;
    }

    if (linkOk)
    {
        currentLight = piLight;
        currentBuzzer = piBuzzer;
    }
    else if (piLight == Light::RED_BLINK)
    {
        // Uu tien 1 tren 2: dang canh bao xam nhap thi giu do nhay va coi
        currentLight = Light::RED_BLINK;
        currentBuzzer = Buzzer::ON;
    }
    else
    {
        currentLight = Light::LINK_LOST; // do vang xen ke
        currentBuzzer = Buzzer::SHORT_BEEP;
    }
    if (localMute)
        currentBuzzer = Buzzer::OFF; // da bam nut: chi tat coi, den giu nguyen
}

void setup()
{
    Serial.begin(115200);
    pinMode(BTN_ACK, INPUT);
    pinMode(BTN_MUTE, INPUT);
    pinMode(BTN_NEXT, INPUT);
    pinMode(BTN_TEST, INPUT);
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(BUZZER, OUTPUT);
    digitalWrite(BUZZER, LOW);

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true); // router bat lai thi tu noi lai
    scanWifiOnce();              // log chan doan: co thay mang trong secrets.h khong
    WiFi.begin(WIFI_SSID, WIFI_PASS);

    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    mqtt.setKeepAlive(10); // broker ~15 s khong nghe thay thi gui LWT "offline"
    mqtt.setCallback(onMessage);
    mqtt.setBufferSize(512); // mac dinh 256 byte: state dai hon bi bo ma khong bao loi
    Serial.println("alarm01: buoc 6 - nut ACK");
    oledBegin(); // khong co man hinh thi chi in loi, van chay tiep
}

// OLED: doi kieu den dang bat sang kieu man hinh
OledMode toOledMode(Light l)
{
    switch (l)
    {
    case Light::RED:
        return OledMode::RED;
    case Light::RED_BLINK:
        return OledMode::RED_BLINK;
    case Light::YELLOW:
        return OledMode::YELLOW;
    case Light::YELLOW_BLINK:
        return OledMode::YELLOW_BLINK;
    case Light::LINK_LOST:
        return OledMode::LINK_LOST;
    case Light::GREEN:
    default:
        return OledMode::GREEN;
    }
}

// OLED: chep tinh trang ESP32 vao scr roi ve theo dung den dang bat
void refreshOled()
{
    uint32_t now = millis();
    scr.wifiOk = WiFi.status() == WL_CONNECTED;
    scr.mqttOk = mqtt.connected();
    scr.lastHbMs = gotHb ? lastHbMs : 0;
    scr.piAlive = scr.mqttOk && gotHb && (now - lastHbMs < HB_TIMEOUT_MS); // giong decideOutputs()
    scr.ackQueued = (uint8_t)ackIds.size();
    scr.buzzerMutedLocal = localMute;
    scr.mqttRc = mqtt.state();
    scr.brokerHost = MQTT_HOST;
    updateOled(toOledMode(currentLight));
}

// SW4: giu >= 0,6 s = sang trang OLED khac, khong ACK (doi ngay khi du thoi gian).
// Bam nhanh: dang o trang 2 thi ve trang 1; dang o trang 1 thi ACK (tinh luc nha nut).
// Co canh bao chua xac nhan thi man tu ve trang 1, nen bam nhanh luc do luon la ACK
const uint32_t LONG_PRESS_MS = 600;
void handleSw4()
{
    static bool lastPressed = false;
    static uint32_t lastChangeMs = 0;
    static uint32_t pressStartMs = 0;
    static bool longDone = false;
    bool pressed = digitalRead(BTN_TEST) == LOW;
    uint32_t now = millis();
    if (pressed != lastPressed && now - lastChangeMs > DEBOUNCE_MS)
    {
        lastChangeMs = now;
        lastPressed = pressed;
        if (pressed)
        {
            pressStartMs = now;
            longDone = false;
        }
        else if (!longDone)
        {
            if (oledPage() != 0)
                oledNextPage(); // dang xem trang 2: bam nhanh de quay ve
            else
                onButton(); // trang 1: xac nhan nhu cac nut khac
        }
    }
    if (lastPressed && !longDone && now - pressStartMs >= LONG_PRESS_MS)
    {
        longDone = true;
        oledNextPage();
    }
}

void loop()
{
    reportWifi();
    connectMqtt();
    mqtt.loop();     // giu ket noi, nhan ban tin
    handleButtons(); // bam nut -> tat coi, nho ma can ACK
    sendAcks();      // gui lap ACK moi giay
    decideOutputs(); // chon den/coi: theo Pi hay "mat Pi"
    updateOutputs(); // khong con delay
    handleSw4();        // SW4: bam nhanh = ACK (o trang 2 thi ve trang 1), giu 0,6 s = chuyen trang
    refreshOled();   // man hinh theo den, ~8 khung/giay
}
