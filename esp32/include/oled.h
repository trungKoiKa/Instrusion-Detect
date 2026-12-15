#pragma once
// Man hinh OLED cho tram canh bao (SafeCam alarm01)
// OLED 128x64 I2C, dia chi 0x3C, SDA = GPIO21, SCL = GPIO22 (header OLED tren bo)
// Man tren bo la SH1106 (1.3"); man SSD1306 (0.96") thi dat OLED_SH1106 = 0 trong oled.cpp
// Man hinh chi HIEN THI, khong doi logic: den/coi van do Pi quyet dinh, 4 nut van deu la ACK.
#include <Arduino.h>
#include <ArduinoJson.h>

// Cung thu tu voi Light trong main.cpp; main.cpp doi Light -> OledMode bang toOledMode()
enum class OledMode
{
    GREEN,
    RED,
    RED_BLINK,
    YELLOW,
    YELLOW_BLINK,
    LINK_LOST
};

// Du lieu man hinh can: lay tu ban tin state va tu chinh ESP32
struct ScreenData
{
    // tu ban tin state (Pi)
    char intrSt[12] = "none"; // none, suspected, alarm, acked
    char intrId[8] = "";
    char zones[16] = "";      // vi du "2,3"
    char obsSt[12] = "ok";    // ok, suspect, lost, lost_acked
    char obsId[8] = "";
    uint8_t pendingCount = 0;
    uint32_t seq = 0;
    // tu ESP32
    bool wifiOk = false;
    bool mqttOk = false;
    bool piAlive = false;
    uint32_t lastHbMs = 0;   // 0 = chua co hb nao
    uint8_t ackQueued = 0;   // so ma dang cho gui ACK (bam nut luc mat mang)
    bool buzzerMutedLocal = false;
    int mqttRc = 0;                 // mqtt.state(): 0 OK, -2 khong toi broker, 4 sai mat khau, 5 khong co quyen
    const char *brokerHost = "";    // MQTT_HOST trong secrets.h
};

extern ScreenData scr;

void oledBegin();                            // goi trong setup()
void screenParseState(JsonDocument &doc);    // goi sau khi doc state thanh cong
void updateOled(OledMode mode);              // goi moi vong loop, tu gioi han ~8 khung/giay
void oledNextPage();                         // trang 1 (trang thai) <-> trang 2 (ket noi)
uint8_t oledPage();                          // 0: trang 1, 1: trang 2
