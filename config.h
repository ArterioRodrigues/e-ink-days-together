#pragma once

// ============================================================
// config.h - project-wide settings for the e-ink bus board
// Include this from any .ino / .cpp:  #include "config.h"
// Everything is constexpr, so it is safe to include in many files
// (no "multiple definition" linker errors).
// ============================================================

// ---------- WiFi ----------
constexpr const char* WIFI_SSID = "kubectl-apply-wifi";
constexpr const char* WIFI_PASS = "!kub3CTL4llDay!";

// ---------- Backend ----------
constexpr const char* URL = "https://latch-personal.arterio369.workers.dev/frame";
constexpr unsigned long REFRESH_INTERVAL_MS = 3UL * 60UL * 1000UL;  // 3 minutes
constexpr unsigned long WIFI_TIMEOUT_MS     = 20000;                // give up after 20 s

// ---------- E-ink display pinout (2.13" B/W, SPI) ----------
//   Display pin -> ESP32 GPIO
//   VCC         -> 3V3
//   GND         -> GND
//   SDI (DIN)   -> GPIO23  (hardware SPI MOSI, fixed)
//   SCLK (CLK)  -> GPIO18  (hardware SPI SCK, fixed)
//   CS          -> EPD_CS
//   D/C         -> EPD_DC
//   RES (RST)   -> EPD_RST
//   BUSY        -> EPD_BUSY
constexpr int EPD_CS   = 5;
constexpr int EPD_DC   = 2;    // GPIO2 is a boot-strapping pin; use 27 if boot gets flaky
constexpr int EPD_RST  = 4;
constexpr int EPD_BUSY = 15;   // GPIO15 is a boot-strapping pin; use 25 if boot gets flaky

// ---------- Display layout (rotation 1 = landscape, 250 x 122) ----------
constexpr int DISPLAY_ROTATION = 1;
constexpr int MAX_ROWS         = 3;
constexpr int ROW_SIZE         = 32;   // pixel height of each row
constexpr int PADDING          = 4;    // top padding inside each row
constexpr int TEXT_SIZE        = 2;    // 12 x 16 px per character

// ---------- Serial ----------
constexpr unsigned long SERIAL_BAUD = 115200;