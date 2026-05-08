# H2Know — Claude Code Context

## Hardware
- **MCU**: ESP32 WROOM (board: `esp32dev`)
- **Sensor**: VL53L0X ToF distance sensor via I2C (SDA=GPIO21, SCL=GPIO22)
- **Display**: SH1106 (or SSD1306) 128×64 OLED via I2C, shared I2C bus with sensor

## Toolchain
- PlatformIO, framework: Arduino
- Build: `pio run`
- Flash: `pio run --target upload`
- Monitor: `pio device monitor` (115200 baud)
- Erase flash: `pio run --target erase`

## Libraries
- `olikraus/U8g2` — display driver (supports both SH1106 and SSD1306)
- `pololu/VL53L0X` — ToF sensor

## Source layout
- `config.h` — all compile-time switches, shared extern globals
- `main.cpp` — globals, `readDist()`, setup/loop
- `calib.h/cpp` — NVS read/write via Preferences (`tankEmpty`, `tankFull`)
- `sensor.h` — `readDist()` declaration
- `display.h/cpp` — U8g2 object, `displayInit()`, `showSetupDisplay()`, `showFillLevel()`
- `wifi_portal.h/cpp` — HTML page, web route handlers, `runSetupPortal()`

## Config switches (src/config.h)
- `MOCK_SENSOR` — simulates sensor, runs WiFi portal, no display needed
- `MOCK_DISPLAY` — fixed tankEmpty=100/tankFull=0, enter 0–100 via serial, no WiFi
- `DISPLAY_SH1106` / `DISPLAY_SSD1306` — select driver
- `DISPLAY_PORTRAIT` — portrait mode (64×128, U8G2_R1); comment out for landscape (128×64, U8G2_R0)

## Key variables
- `tankEmpty` — distance (mm) when tank is empty (sensor far from water)
- `tankFull` — distance (mm) when tank is full (sensor close to water)
- `lastDist` — most recent sensor reading in mm

## Fill level calculation
- `pct = 100 * (tankEmpty - dist) / (tankEmpty - tankFull)`
- Clamped: dist ≤ tankFull → 100%, dist ≥ tankEmpty → 0%
