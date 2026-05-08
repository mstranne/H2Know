#include "config.h"
#include "display.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

#ifndef MOCK_SENSOR
#ifdef DISPLAY_PORTRAIT
#define U8G2_ROTATION U8G2_R1   // 90° — virtual 64×128
#else
#define U8G2_ROTATION U8G2_R0   // 0°  — virtual 128×64
#endif
#ifdef DISPLAY_SH1106
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_ROTATION);
#else
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_ROTATION);
#endif
#endif

extern uint16_t tankEmpty;
extern uint16_t tankFull;

void displayInit() {
#ifndef MOCK_SENSOR
    if (!u8g2.begin()) {
        Serial.println("Display not found! (I2C error)");
        return;
    }
    Serial.println("Display OK");
#endif
}

void showSetupDisplay(int secsLeft) {
#ifdef MOCK_SENSOR
    Serial.printf("Setup running – %02d:%02d remaining\n", secsLeft / 60, secsLeft % 60);
#else
    char tBuf[8];
    snprintf(tBuf, sizeof(tBuf), "%02d:%02d", secsLeft / 60, secsLeft % 60);
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tr);
#ifdef DISPLAY_PORTRAIT
    // 64×128
    u8g2.drawStr(0,  12, "== Setup ==");
    u8g2.drawStr(0,  28, "WLAN:");
    u8g2.drawStr(0,  40, "H2Know");
    u8g2.drawStr(0,  52, "-Setup");
    u8g2.drawStr(0,  68, "192.168.");
    u8g2.drawStr(0,  80, "4.1");
    u8g2.drawStr(0,  96, "Timeout:");
    u8g2.drawStr(0, 108, tBuf);
#else
    // 128×64
    u8g2.drawStr(0,  12, "== Setup ==");
    u8g2.drawStr(0,  26, "WLAN: H2Know-Setup");
    u8g2.drawStr(0,  40, "IP:   192.168.4.1");
    u8g2.drawStr(0,  54, "Timeout:");
    u8g2.drawStr(54, 54, tBuf);
#endif
    u8g2.sendBuffer();
#endif
}

void showFillLevel(uint16_t dist) {
    int pct;
    if (dist <= tankFull)       pct = 100;
    else if (dist >= tankEmpty) pct = 0;
    else pct = 100L * (tankEmpty - dist) / (tankEmpty - tankFull);

#ifdef MOCK_SENSOR
    Serial.printf("Fill level: %d%% (%d mm)\n", pct, dist);
#else
    int show = pct > 99 ? 99 : pct;
    u8g2.clearBuffer();

#ifdef DISPLAY_PORTRAIT
    // Portrait 64×128 — fill rises from bottom, two digits stacked
    const int bodyX = 2, bodyY = 2, bodyW = 60, bodyH = 124;
    const int fillX = bodyX + 2, fillY0 = bodyY + 2;
    const int fillW = bodyW - 4, fillMaxH = bodyH - 4;

    int fillH = (long)fillMaxH * pct / 100;
    int fillY = fillY0 + fillMaxH - fillH;

    u8g2.setDrawColor(1);
    if (fillH > 0) u8g2.drawBox(fillX, fillY, fillW, fillH);
    u8g2.drawFrame(bodyX, bodyY, bodyW, bodyH);

    u8g2.setFontMode(1);
    u8g2.setDrawColor(2);
    u8g2.setFont(u8g2_font_logisoso42_tr);

    char tens[2]  = { (char)('0' + show / 10), 0 };
    char units[2] = { (char)('0' + show % 10), 0 };
    int dw = u8g2.getStrWidth("0");
    int dx = (64 - dw) / 2;
    u8g2.drawStr(dx, fillY0 + 49,  tens);
    u8g2.drawStr(dx, fillY0 + 108, units);

#else
    // Landscape 128×64 — fill grows from left, two digits centered
    const int bodyX = 2, bodyY = 2, bodyW = 124, bodyH = 60;
    const int fillX0 = bodyX + 2, fillY = bodyY + 2;
    const int fillMaxW = bodyW - 4, fillH = bodyH - 4;

    int fillW = (long)fillMaxW * pct / 100;

    u8g2.setDrawColor(1);
    if (fillW > 0) u8g2.drawBox(fillX0, fillY, fillW, fillH);
    u8g2.drawFrame(bodyX, bodyY, bodyW, bodyH);

    u8g2.setFontMode(1);
    u8g2.setDrawColor(2);
    u8g2.setFont(u8g2_font_logisoso42_tr);

    char buf[3];
    snprintf(buf, sizeof(buf), "%02d", show);
    int tw = u8g2.getStrWidth(buf);
    int tx = (128 - tw) / 2;
    u8g2.drawStr(tx, bodyY + 2 + 46, buf);
#endif

    u8g2.setFontMode(0);
    u8g2.setDrawColor(1);
    u8g2.sendBuffer();
#endif
}
