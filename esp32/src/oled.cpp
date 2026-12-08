// Man hinh OLED: chon noi dung theo dung kieu den da quyet dinh => man hinh luon khop voi den
// Font mac dinh khong co dau tieng Viet => hien thi khong dau.
#include "oled.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
// Chon chip man hinh: 1 = SH1106 (man 1.3", man tren bo hien tai), 0 = SSD1306 (man 0.96")
#define OLED_SH1106 1
#if OLED_SH1106
#include <Adafruit_SH110X.h>
#define OLED_WHITE SH110X_WHITE
#define OLED_BLACK SH110X_BLACK
#else
#include <Adafruit_SSD1306.h>
#define OLED_WHITE SSD1306_WHITE
#define OLED_BLACK SSD1306_BLACK
#endif
#include <stdarg.h>

const uint8_t OLED_SDA = 21;
const uint8_t OLED_SCL = 22;
const uint8_t OLED_ADDR = 0x3C;
const uint8_t OLED_ROTATION = 2;      // 0: mac dinh, 2: xoay 180 do (man lap nguoc tren bo)
const uint32_t OLED_REFRESH_MS = 500; // ve lai toi da 2 lan/giay, du cho dong ho "X s truoc"

#if OLED_SH1106
Adafruit_SH1106G oled(128, 64, &Wire, -1);
#else
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
#endif
bool oledOk = false;
ScreenData scr;

void screenParseState(JsonDocument &doc)
{
    // id co the la null: toan tu | tra ve gia tri mac dinh
    strlcpy(scr.intrSt, doc["intr"]["st"] | "none", sizeof(scr.intrSt));
    strlcpy(scr.intrId, doc["intr"]["id"] | "", sizeof(scr.intrId));
    strlcpy(scr.obsSt, doc["obs"]["st"] | "ok", sizeof(scr.obsSt));
    strlcpy(scr.obsId, doc["obs"]["id"] | "", sizeof(scr.obsId));
    scr.pendingCount = doc["pending"].size();
    scr.seq = doc["seq"] | 0;

    scr.zones[0] = '\0';
    JsonArray zs = doc["intr"]["zones"]; // giu mang trong bien, tranh tham chieu toi doi tuong tam
    for (JsonVariant z : zs)
    {
        char buf[5];
        snprintf(buf, sizeof(buf), scr.zones[0] ? ",%d" : "%d", z.as<int>());
        strlcat(scr.zones, buf, sizeof(scr.zones));
    }
}

void oledBegin()
{
    Wire.begin(OLED_SDA, OLED_SCL);
    Wire.setClock(400000); // 400 kHz: ve 1 khung ~25 ms
#if OLED_SH1106
    oledOk = oled.begin(OLED_ADDR, true);
#else
    oledOk = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
#endif
    if (!oledOk)
    {
        // Khong co man hinh thi bo qua, firmware van chay nhu cu
        Serial.println("[OLED] khong tim thay man hinh");
        return;
    }
    oled.setRotation(OLED_ROTATION);
    oled.setTextWrap(false); // chu dai thi cat, khong tran xuong dong duoi
    oled.clearDisplay();
    oled.setTextColor(OLED_WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.println("SafeCam alarm01");
    oled.println("Dang khoi dong...");
    oled.display();
}

// Dong 1: tinh trang ket noi
static void drawHeader()
{
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.printf("W:%s M:%s Pi:%s",
                scr.wifiOk ? "OK" : "--",
                scr.mqttOk ? "OK" : "--",
                scr.piAlive ? "OK" : "--");
    oled.drawFastHLine(0, 9, 128, OLED_WHITE);
}

// Tieu de chu to (size 2: toi da 10 ky tu), dao mau khi can bao dong
static void drawTitle(const char *title, bool inverted)
{
    if (inverted)
    {
        oled.fillRect(0, 12, 128, 18, OLED_WHITE);
        oled.setTextColor(OLED_BLACK);
    }
    oled.setTextSize(2);
    oled.setCursor(2, 14);
    oled.print(title);
    oled.setTextColor(OLED_WHITE);
    oled.setTextSize(1);
}

// row 0..3 cho 4 dong nho phia duoi (y = 33, 41, 49, 57), toi da 21 ky tu
static void line(uint8_t row, const char *fmt, ...)
{
    char buf[22];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    oled.setCursor(0, 33 + row * 8);
    oled.print(buf);
}

void updateOled(OledMode mode)
{
    if (!oledOk)
        return;
    static uint32_t lastDraw = 0;
    if (lastDraw != 0 && millis() - lastDraw < OLED_REFRESH_MS)
        return; // khong chan loop()
    lastDraw = millis();

    bool phase = ((millis() / 500) % 2) == 0; // nhay cung nhip voi LED
    oled.clearDisplay();
    drawHeader();

    switch (mode)
    {
    case OledMode::RED_BLINK: // Uu tien 1: dang canh bao xam nhap
        drawTitle("XAM NHAP!", phase);
        line(0, "Su kien: %s", scr.intrId);
        line(1, "Khu: %s", scr.zones);
        if (scr.buzzerMutedLocal)
            line(2, "Da tat coi tai cho");
        line(3, "Bam nut de xac nhan");
        break;

    case OledMode::LINK_LOST: // Uu tien 2: mat tin hieu tu Pi
        drawTitle("MAT PI", phase);
        if (!scr.wifiOk)
            line(0, "Mat WiFi");
        else if (!scr.mqttOk)
            line(0, "Mat ket noi broker");
        else
            line(0, "Pi khong gui nhip hb");
        if (scr.lastHbMs)
            line(1, "Nhip cuoi: %lus truoc", (unsigned long)((millis() - scr.lastHbMs) / 1000));
        else
            line(1, "Chua nhan nhip nao");
        if (scr.ackQueued)
            line(2, "ACK cho gui: %u ma", (unsigned)scr.ackQueued);
        line(3, "Kiem tra Pi/router");
        break;

    case OledMode::YELLOW_BLINK: // Uu tien 3: canh bao quan sat chua xac nhan
        drawTitle("MAT HINH", phase);
        line(0, "Su kien: %s", scr.obsId);
        line(1, "Camera bi che/mat anh");
        if (scr.buzzerMutedLocal)
            line(2, "Da tat coi tai cho");
        line(3, "Bam nut de xac nhan");
        break;

    case OledMode::RED: // Uu tien 4: xam nhap da xac nhan, cho vang
        drawTitle("DA BAM NUT", false);
        line(0, "Xam nhap %s", scr.intrId);
        line(1, "Khu: %s", scr.zones);
        line(2, "Cho khu cam vang...");
        break;

    case OledMode::YELLOW: // Uu tien 5: mat quan sat, da xac nhan
        drawTitle("CAMERA LOI", false);
        line(0, "Su kien: %s (da XN)", scr.obsId);
        line(1, "Cho camera nhin lai");
        break;

    case OledMode::GREEN: // Uu tien 6: binh thuong
    default:
        drawTitle("AN TOAN", false);
        line(0, "Khong co canh bao");
        if (scr.lastHbMs)
            line(1, "Pi: nhip %lus truoc", (unsigned long)((millis() - scr.lastHbMs) / 1000));
        line(3, "seq %lu", (unsigned long)scr.seq);
        break;
    }
    oled.display();
}
