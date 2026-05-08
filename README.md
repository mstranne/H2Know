# H2Know

ESP32-based water level monitor with ToF sensor, calibration portal, and OLED display.

## Hardware

| Component | Description |
|---|---|
| ESP32 WROOM | Microcontroller |
| VL53L0X | Time-of-Flight distance sensor (I2C) |
| SH1106 / SSD1306 128×64 | OLED display (I2C) |

## Features

- **WiFi calibration portal** — on boot the ESP opens an access point for 30 minutes; set tank empty/full distances via browser, saved to NVS
- **Fill level display** — frame with rising fill bar and large two-digit percentage, portrait or landscape
- **Three build modes** — real operation, WiFi mock (no sensor/display), display mock (no WiFi/sensor)

## Configuration

All options are in `src/config.h`:

| Define | Effect |
|---|---|
| `MOCK_SENSOR` | Test WiFi portal without sensor or display |
| `MOCK_DISPLAY` | Test display — enter 0–100 via serial monitor |
| `DISPLAY_SH1106` / `DISPLAY_SSD1306` | Select display driver |
| `DISPLAY_PORTRAIT` | Portrait (64×128) — comment out for landscape (128×64) |

## Source layout

```
src/
  config.h        — defines, shared globals
  main.cpp        — globals, sensor read, setup/loop
  calib.h/cpp     — NVS save/load (tankEmpty, tankFull)
  sensor.h        — readDist() declaration
  display.h/cpp   — U8g2 init, showSetupDisplay(), showFillLevel()
  wifi_portal.h/cpp — captive portal, web handlers, runSetupPortal()
```

## Development

```bash
# Build
pio run

# Flash
pio run --target upload

# Serial monitor (115200 baud)
pio device monitor

# Erase flash (use if boot loops after brownout)
pio run --target erase
```

## Calibration

The sensor measures distance from above. Sensor points down toward the water surface.

- `tankEmpty` — large distance (sensor far from water, tank empty)
- `tankFull` — small distance (sensor close to water, tank full)

Connect to **H2Know-Setup** WiFi, open `192.168.4.1`, set both values, press Done.
