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
#include <WiFi.h>

const uint8_t OLED_SDA = 21;
const uint8_t OLED_SCL = 22;
const uint8_t OLED_ADDR = 0x3C;
const uint8_t OLED_ROTATION = 0;      // 0: mac dinh (dung voi man tren bo), 2: xoay 180 do
// Lat guong bang lenh cua chip (setRotation khong lat guong duoc).
// Chu nguoc trai-phai thi doi OLED_MIRROR_X; chu lon dau thi doi OLED_MIRROR_Y
const bool OLED_MIRROR_X = false;
const bool OLED_MIRROR_Y = false;
const uint32_t OLED_REFRESH_MS = 120; // ~8 khung/giay cho hieu ung; moi lan ve ~25 ms
const uint32_t SPLASH_MS = 2000;      // man hinh chao luc khoi dong
uint32_t oledStartMs = 0;
const uint32_t PAGE_TIMEOUT_MS = 30000; // trang 2 tu ve trang 1 sau 30 s

static uint8_t page = 0;          // 0: trang thai, 1: ket noi
static uint32_t pageSinceMs = 0;
static uint32_t lastDraw = 0;     // 0 = ve ngay o lan goi sau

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
    // Mac dinh thu vien dat 0xA1 (cot dao) va 0xC8 (hang dao); lat thi gui lenh nguoc lai
#if OLED_SH1106
    oled.oled_command(OLED_MIRROR_X ? 0xA0 : 0xA1);
    oled.oled_command(OLED_MIRROR_Y ? 0xC0 : 0xC8);
#else
    oled.ssd1306_command(OLED_MIRROR_X ? 0xA0 : 0xA1);
    oled.ssd1306_command(OLED_MIRROR_Y ? 0xC0 : 0xC8);
#endif
    oled.setTextWrap(false); // chu dai thi cat, khong tran xuong dong duoi
    oledStartMs = millis();
}

// ----- Bieu tuong 16x16, ve bang hinh co ban cua Adafruit GFX -----
enum class Icon
{
    PERSON,     // xam nhap
    LINK_LOST,  // mat Pi: song WiFi bi gach
    CAMERA_OFF, // mat hinh / camera loi: camera bi gach
    HOURGLASS,  // cho khu cam vang
    CHECK       // an toan
};

static void drawIcon(Icon icon, int16_t x, int16_t y, uint16_t c, bool phase)
{
    switch (icon)
    {
    case Icon::PERSON:
        oled.fillCircle(x + 8, y + 3, 3, c);
        oled.fillRoundRect(x + 3, y + 8, 10, 8, 2, c);
        break;
    case Icon::LINK_LOST:
        oled.fillCircle(x + 8, y + 14, 1, c);
        oled.drawCircleHelper(x + 8, y + 14, 5, 1 | 2, c);
        oled.drawCircleHelper(x + 8, y + 14, 9, 1 | 2, c);
        oled.drawLine(x + 1, y + 1, x + 15, y + 15, c);
        oled.drawLine(x + 2, y + 1, x + 15, y + 14, c);
        break;
    case Icon::CAMERA_OFF:
        oled.drawRoundRect(x + 1, y + 5, 14, 10, 2, c);
        oled.fillRect(x + 4, y + 3, 5, 2, c);
        oled.drawCircle(x + 8, y + 10, 3, c);
        oled.drawLine(x, y + 1, x + 15, y + 16, c);
        oled.drawLine(x + 1, y + 1, x + 15, y + 15, c);
        break;
    case Icon::HOURGLASS:
        oled.drawFastHLine(x + 2, y, 12, c);
        oled.drawFastHLine(x + 2, y + 15, 12, c);
        oled.drawTriangle(x + 3, y + 1, x + 12, y + 1, x + 8, y + 8, c);
        oled.drawTriangle(x + 3, y + 14, x + 12, y + 14, x + 8, y + 8, c);
        // cat chay: nua tren / nua duoi doi nhau theo nhip
        if (phase)
            oled.fillTriangle(x + 4, y + 2, x + 11, y + 2, x + 8, y + 7, c);
        else
            oled.fillTriangle(x + 4, y + 13, x + 11, y + 13, x + 8, y + 9, c);
        break;
    case Icon::CHECK:
        oled.drawCircle(x + 8, y + 8, 7, c);
        oled.drawLine(x + 4, y + 8, x + 7, y + 11, c);
        oled.drawLine(x + 4, y + 9, x + 7, y + 12, c);
        oled.drawLine(x + 7, y + 11, x + 12, y + 5, c);
        oled.drawLine(x + 7, y + 12, x + 12, y + 6, c);
        break;
    }
}

// Tim nho o goc duoi phai, dap moi lan nhan nhip hb cua Pi
static void drawHeart(int16_t x, int16_t y)
{
    oled.fillCircle(x - 2, y, 2, OLED_WHITE);
    oled.fillCircle(x + 2, y, 2, OLED_WHITE);
    oled.fillTriangle(x - 4, y + 1, x + 4, y + 1, x, y + 5, OLED_WHITE);
}

// Man hinh chao luc khoi dong: chu SafeCam va thanh tien trinh
static void drawSplash(uint32_t elapsed)
{
    oled.setTextSize(2);
    oled.setCursor(22, 8);
    oled.print("SafeCam");
    oled.setTextSize(1);
    oled.setCursor(22, 30);
    oled.print("Tram canh bao");
    oled.drawRect(14, 46, 100, 8, OLED_WHITE);
    oled.fillRect(16, 48, (int16_t)(96 * elapsed / SPLASH_MS), 4, OLED_WHITE);
}

static void line(int8_t row, const char *fmt, ...); // dinh nghia o duoi

// Dong 1: tinh trang ket noi, goc phai la so trang
static void drawHeader()
{
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.printf("W:%s M:%s Pi:%s",
                scr.wifiOk ? "OK" : "--",
                scr.mqttOk ? "OK" : "--",
                scr.piAlive ? "OK" : "--");
    oled.setCursor(110, 0);
    oled.print("1/2");
}

uint8_t oledPage()
{
    return page;
}

void oledNextPage()
{
    if (!oledOk)
        return; // khong co man hinh thi luon o trang 1, SW4 bam nhanh van la ACK
    page = (page + 1) % 2;
    pageSinceMs = millis();
    lastDraw = 0; // ve lai ngay, khong cho nhip sau
    Serial.printf("OLED trang %u\n", (unsigned)(page + 1));
}

// Y nghia ma loi PubSubClient
static const char *mqttRcText(int rc)
{
    switch (rc)
    {
    case 0:
        return "OK";
    case -4:
        return "het thoi gian";
    case -3:
        return "mat ket noi";
    case -2:
        return "ko toi broker";
    case -1:
        return "chua noi";
    case 4:
        return "sai mat khau";
    case 5:
        return "khong co quyen";
    default:
        return "loi";
    }
}

// Trang 2: ket noi. Dong tieu de dao mau, 6 dong thong tin
static void drawConnPage(uint32_t now)
{
    oled.fillRect(0, 0, 128, 9, OLED_WHITE);
    oled.setTextColor(OLED_BLACK);
    oled.setCursor(2, 1);
    oled.print("KET NOI");
    oled.setCursor(110, 1);
    oled.print("2/2");
    oled.setTextColor(OLED_WHITE);

    if (scr.wifiOk)
    {
        line(-3, "WiFi:%s", WiFi.SSID().c_str());
        line(-2, "IP:%s", WiFi.localIP().toString().c_str());
        line(-1, "Song:%d dBm", (int)WiFi.RSSI());
    }
    else
    {
        line(-3, "WiFi: dang noi%s", (now / 400) % 2 ? ".." : "");
    }
    line(0, "Broker:%s", scr.brokerHost);
    line(1, "MQTT:%d %s", scr.mqttRc, mqttRcText(scr.mqttRc));
    if (scr.lastHbMs)
        line(2, "Pi:nhip %lus truoc", (unsigned long)((now - scr.lastHbMs) / 1000));
    else
        line(2, "Pi:chua co nhip hb");
}

// Khung tieu de (y 10..31): bieu tuong + chu to (size 2: toi da 8 ky tu).
// alarm = true: nen nhay dao mau cung nhip den, vien net dut chay vong quanh khung
static void drawTitle(Icon icon, const char *title, bool alarm, bool phase)
{
    const int16_t X = 0, Y = 10, W = 128, H = 22;
    bool inverted = alarm && phase;
    uint16_t fg = inverted ? OLED_BLACK : OLED_WHITE;

    if (inverted)
        oled.fillRect(X + 1, Y + 1, W - 2, H - 2, OLED_WHITE);

    if (alarm)
    {
        uint8_t off = (millis() / 80) % 8; // dich 1 diem anh moi 80 ms
        for (int16_t i = 0; i < W; i++)
        {
            if (((i + off) & 7) < 4)
                oled.drawPixel(X + i, Y, OLED_WHITE); // canh tren chay sang phai
            if (((i + 8 - off) & 7) < 4)
                oled.drawPixel(X + i, Y + H - 1, OLED_WHITE); // canh duoi chay sang trai
        }
        for (int16_t j = 0; j < H; j++)
        {
            if (((j + 8 - off) & 7) < 4)
                oled.drawPixel(X, Y + j, OLED_WHITE);
            if (((j + off) & 7) < 4)
                oled.drawPixel(X + W - 1, Y + j, OLED_WHITE);
        }
    }
    else
    {
        oled.drawRoundRect(X, Y, W, H, 3, OLED_WHITE);
    }

    drawIcon(icon, X + 3, Y + 3, fg, phase);
    oled.setTextColor(fg);
    oled.setTextSize(2);
    oled.setCursor(X + 22, Y + 4);
    oled.print(title);
    oled.setTextColor(OLED_WHITE);
    oled.setTextSize(1);
}

// row 0..3 cho 4 dong nho phia duoi (y = 33, 41, 49, 57), toi da 21 ky tu.
// Trang 2 dung them row -3..-1 (y = 9, 17, 25)
static void line(int8_t row, const char *fmt, ...)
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
    uint32_t now = millis();
    // Canh bao chua xac nhan thi luon ve trang 1, de nguoi truc khong bo lo.
    // Kiem tra moi vong loop (truoc gioi han khung) de SW4 bam nhanh luc do chac chan la ACK
    if (page != 0 && (mode == OledMode::RED_BLINK || mode == OledMode::YELLOW_BLINK ||
                      now - pageSinceMs > PAGE_TIMEOUT_MS))
    {
        page = 0;
        lastDraw = 0;
    }
    if (lastDraw != 0 && now - lastDraw < OLED_REFRESH_MS)
        return; // khong chan loop()
    lastDraw = now;

    oled.clearDisplay();

    if (now - oledStartMs < SPLASH_MS)
    {
        drawSplash(now - oledStartMs);
        oled.display();
        return;
    }

    if (page == 1)
    {
        drawConnPage(now);
        oled.display();
        return;
    }

    bool phase = ((now / 500) % 2) == 0;      // nhay cung nhip voi LED
    const char *dots[] = {"", ".", "..", "..."}; // dau cham chay cho dong "cho"
    const char *d = dots[(now / 400) % 4];
    drawHeader();

    switch (mode)
    {
    case OledMode::RED_BLINK: // Uu tien 1: dang canh bao xam nhap
        drawTitle(Icon::PERSON, "XAM NHAP", true, phase);
        line(0, "Su kien: %s", scr.intrId);
        line(1, "Khu: %s", scr.zones);
        if (scr.buzzerMutedLocal)
            line(2, "Da tat coi tai cho");
        line(3, "Bam nut de xac nhan");
        break;

    case OledMode::LINK_LOST: // Uu tien 2: mat tin hieu tu Pi
        drawTitle(Icon::LINK_LOST, "MAT PI", true, phase);
        if (!scr.wifiOk)
            line(0, "Mat WiFi%s", d);
        else if (!scr.mqttOk)
            line(0, "Mat ket noi broker");
        else
            line(0, "Pi khong gui nhip hb");
        if (scr.lastHbMs)
            line(1, "Nhip cuoi: %lus truoc", (unsigned long)((now - scr.lastHbMs) / 1000));
        else
            line(1, "Chua nhan nhip nao");
        if (scr.ackQueued)
            line(2, "ACK cho gui: %u ma", (unsigned)scr.ackQueued);
        line(3, "Kiem tra Pi/router");
        break;

    case OledMode::YELLOW_BLINK: // Uu tien 3: canh bao quan sat chua xac nhan
        drawTitle(Icon::CAMERA_OFF, "MAT HINH", true, phase);
        line(0, "Su kien: %s", scr.obsId);
        line(1, "Camera bi che/mat anh");
        if (scr.buzzerMutedLocal)
            line(2, "Da tat coi tai cho");
        line(3, "Bam nut de xac nhan");
        break;

    case OledMode::RED: // Uu tien 4: xam nhap da xac nhan, cho vang
        drawTitle(Icon::HOURGLASS, "CHO VANG", false, phase);
        line(0, "Da xac nhan %s", scr.intrId);
        line(1, "Khu: %s", scr.zones);
        line(2, "Cho khu cam vang%s", d);
        break;

    case OledMode::YELLOW: // Uu tien 5: mat quan sat, da xac nhan
        drawTitle(Icon::CAMERA_OFF, "CAMERA", false, phase);
        line(0, "Mat hinh %s (da XN)", scr.obsId);
        line(1, "Cho camera nhin lai%s", d);
        break;

    case OledMode::GREEN: // Uu tien 6: binh thuong
    default:
        drawTitle(Icon::CHECK, "AN TOAN", false, phase);
        line(0, "Khong co canh bao");
        if (scr.lastHbMs)
            line(1, "Pi: nhip %lus truoc", (unsigned long)((now - scr.lastHbMs) / 1000));
        line(3, "seq %lu", (unsigned long)scr.seq);
        if (scr.piAlive && now - scr.lastHbMs < 300)
            drawHeart(121, 58); // tim dap theo nhip hb (2 s/lan)
        break;
    }
    oled.display();
}
