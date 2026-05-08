#pragma once
#include <stdint.h>

#define LED_BUILTIN       2
#define PORTAL_TIMEOUT_MS (30UL * 60UL * 1000UL)

// ── Debug mode ────────────────────────────────────────────────────────────────
// Uncomment exactly one — both commented out = real operation
// #define MOCK_SENSOR    // Test WiFi portal: no display, no sensor, serial only
// #define MOCK_DISPLAY   // Test display: enter sensor value via serial (0-100)

// ── Display driver ────────────────────────────────────────────────────────────
#define DISPLAY_SH1106    // For SSD1306: comment this line, uncomment next
// #define DISPLAY_SSD1306

// ── Display orientation ───────────────────────────────────────────────────────
#define DISPLAY_PORTRAIT  // Portrait (64×128) — comment out for landscape (128×64)

// ── Shared globals (defined in main.cpp) ──────────────────────────────────────
extern uint16_t tankEmpty;
extern uint16_t tankFull;
extern uint16_t lastDist;
extern bool     portalDone;
