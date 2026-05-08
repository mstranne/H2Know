#include "config.h"
#include "calib.h"
#include "sensor.h"
#include "display.h"
#include "wifi_portal.h"
#include <Arduino.h>
#include <WiFi.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

#ifndef MOCK_SENSOR
#include <Wire.h>
#include <VL53L0X.h>
static VL53L0X sensor;
#endif

uint16_t tankEmpty  = 800;
uint16_t tankFull   = 100;
uint16_t lastDist   = 0;
bool     portalDone = false;

uint16_t readDist() {
#ifdef MOCK_SENSOR
    lastDist = 100 + (millis() / 1000);
    return lastDist;
#elif defined(MOCK_DISPLAY)
    if (Serial.available()) {
        int val = Serial.parseInt();
        if (val >= 0 && val <= 100) {
            lastDist = val;
            Serial.printf(">> Distance set: %d\n", lastDist);
        }
    }
    return lastDist;
#else
    uint16_t d = sensor.readRangeContinuousMillimeters();
    if (!sensor.timeoutOccurred()) lastDist = d;
    return lastDist;
#endif
}

void setup() {
    WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
    WiFi.mode(WIFI_OFF);
    btStop();
    setCpuFrequencyMhz(80);

    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);

#if defined(MOCK_DISPLAY)
    tankEmpty = 100;
    tankFull  = 0;
    lastDist  = 50;
    Wire.begin(21, 22);
    displayInit();
    Serial.println("MOCK_DISPLAY active – enter value (0-100) + Enter");

#elif defined(MOCK_SENSOR)
    loadCalib();
    Serial.println("MOCK_SENSOR active – sensor simulated (+1mm/s from 100mm)");
    runSetupPortal();

#else
    Wire.begin(21, 22);
    displayInit();
    if (!sensor.init()) {
        Serial.println("Sensor not found!");
        while (true);
    }
    sensor.setTimeout(500);
    sensor.startContinuous(100);
    loadCalib();
    runSetupPortal();
#endif
}

void loop() {
#ifndef MOCK_SENSOR
    uint16_t dist = readDist();
    showFillLevel(dist);
    delay(100);
#endif
}
