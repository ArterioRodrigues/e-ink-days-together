#pragma once

// ============================================================
// config.h - project-wide settings for the e-ink bus board
// Include this from any .ino / .cpp:  #include "config.h"
// Everything is constexpr, so it is safe to include in many files
// (no "multiple definition" linker errors).
// ============================================================

// ---------- Serial ----------
constexpr unsigned long SERIAL_BAUD = 115200;

// ---------- WiFi ----------
constexpr const char *WIFI_SSID = "kubectl-apply-wifi";
constexpr const char *WIFI_PASS = "!kub3CTL4llDay!";

// ---------- Backend ----------
constexpr const char *DATA_URL = "https://raw.githubusercontent.com/ArterioRodrigues/e-ink-days-together/refs/heads/main/data/data.json";
constexpr const char *IMAGES_URL = "https://raw.githubusercontent.com/ArterioRodrigues/e-ink-days-together/refs/heads/main/data/images/";
constexpr const char *FW_INFO_URL = "https://raw.githubusercontent.com/ArterioRodrigues/e-ink-days-together/refs/heads/main/data/firmware.json";

constexpr unsigned long DATA_VERSION = 1;
constexpr unsigned long FW_VERSION = 1;
constexpr unsigned long POLL_MS = 60000;

// ---------- E-ink display pinout  ----------
//   Display pin -> ESP32 GPIO
//   VCC         -> 3V3
//   GND         -> GND
//   SDI (DIN)   -> GPIO23  (hardware SPI MOSI, fixed)
//   SCLK (CLK)  -> GPIO18  (hardware SPI SCK, fixed)
//   CS          -> EPD_CS
//   D/C         -> EPD_DC
//   RES (RST)   -> EPD_RST
//   BUSY        -> EPD_BUSY
constexpr int EPD_CS = 5;
constexpr int EPD_DC = 2;
constexpr int EPD_RST = 4;
constexpr int EPD_BUSY = 15;
