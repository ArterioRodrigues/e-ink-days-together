#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "display.h"
#include "config.h"

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(
	GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)
);

void drawHeart(int16_t cx, int16_t cy, int16_t r) {
  display.fillCircle(cx - r, cy, r, GxEPD_BLACK);
  display.fillCircle(cx + r, cy, r, GxEPD_BLACK);
  display.fillRect(cx - 2 * r, cy, 4 * r, r, GxEPD_BLACK);
  display.fillTriangle(
    cx - (int16_t)(1.8 * r), cy + r,
    cx + (int16_t)(1.8 * r), cy + r,
    cx,                      cy + 3 * r,
    GxEPD_BLACK);
}

void drawText(int16_t x, int16_t y, const char *str, int16_t size = 1) {
  display.setTextSize(size);
  display.setCursor(x, y);
  display.print(str);
}

void drawHeaderSection() {
  display.setFont(&FreeMonoBold9pt7b);
  drawText(24, 36, "Days together");

  display.setFont(&FreeMonoBold12pt7b);
  drawText(24, 72, "352", 3);
  drawHeart(350, 30, 8);

  //display.drawFastHLine(24, 90, 352, GxEPD_BLACK);
}

void drawPills() {
  // Left pill: visit countdown
  display.drawRoundRect(24, 104, 162, 56, 14, GxEPD_BLACK);
  display.setFont(&FreeMonoBold9pt7b);
  drawText(44, 124, "Next visit in");
  display.setFont(&FreeMonoBold12pt7b);
  drawText(44, 148, "15 days");

  // Right pill: her local time
  display.drawRoundRect(198, 104, 178, 56, 14, GxEPD_BLACK);
  display.setFont(&FreeMonoBold9pt7b);
  drawText(218, 124, "Her time");
  display.setFont(&FreeMonoBold12pt7b);
  drawText(218, 148, "9:41 PM");
}

void drawNote() {
  display.drawFastHLine(24, 176, 352, GxEPD_BLACK);
  drawHeart(36, 204, 6);

  display.setFont(&FreeMonoBold12pt7b);
  drawText(24, 236, "Thinking about");
  drawText(24, 258, "you today.");
}

void drawPhotoPlaceholder() {
  // Replace with display.drawBitmap() once the 114x84 dithered photo is ready
  display.drawRoundRect(252, 186, 114, 84, 6, GxEPD_BLACK);
  display.fillCircle(290, 210, 9, GxEPD_BLACK);                // moon
  display.fillTriangle(258, 268, 288, 242, 318, 268, GxEPD_BLACK);  // hill
  display.fillTriangle(296, 268, 328, 238, 360, 268, GxEPD_BLACK);  // hill
  display.fillCircle(340, 204, 2, GxEPD_BLACK);                // stars
  display.fillCircle(352, 220, 1, GxEPD_BLACK);
}

void drawFooter() {
  display.setFont(&FreeMonoBold9pt7b);
  drawText(24, 286, "Updated 9:14 PM");
}

void drawScreen() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);

    drawHeaderSection();
    drawPills();
    drawNote();
    drawPhotoPlaceholder();
    drawFooter();
  } while (display.nextPage());
}

void connectDisplay() {
	display.init(SERIAL_BAUD);
	display.setRotation(1);

	
	display.setFullWindow();
	display.firstPage();
	display.setTextColor(GxEPD_BLACK);

	
	drawHeaderSection();
	display.nextPage();
	display.hibernate();
}