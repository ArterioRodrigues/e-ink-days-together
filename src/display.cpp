#include "display.h"
#include "config.h"
#include "data.h"

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));
void dumpDataToScreen(const OnBoardData &data) {
  display.setTextSize(1);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(false);

  int y = 10;
  const int LH = 10;                 // line height for the built-in 6x8 font
  auto line = [&](const String &s) {
    if (y > 290) return;             // stop at the bottom of the screen
    display.setCursor(8, y);
    display.print(s);
    y += LH;
  };

  line("v" + String(data.version));
  line("next:  " + data.nextVisitDate);
  line("first: " + data.firstDate);

  line("notes (" + String(data.notes.size()) + "):");
  for (const String &n : data.notes) line(" " + n);

  line("movies (" + String(data.movies.size()) + "):");
  for (const auto &row : data.movies) {
    String s = " ";
    for (size_t j = 0; j < row.size(); j++) {
      if (j) s += " | ";
      s += row[j];
    }
    line(s);
  }

  line("images (" + String(data.images.size()) + "):");
  for (const auto &img : data.images) {
    line(" " + img.id + " " + img.path + " " + String(img.width) + "x" +
         String(img.height) + " " + img.format);
  }
}

void connectDisplay() { 
	static bool first = true;
	OnBoardData data = getData();
	
	display.init(SERIAL_BAUD, first, 2, false);
	first = false;
	display.setRotation(0);
	display.setFullWindow();
	display.firstPage();
	
	do {
	  display.fillScreen(GxEPD_WHITE);
	  display.drawRoundRect(4, 4, 392, 292, 10, GxEPD_BLACK);
	  dumpDataToScreen(data);
	} while (display.nextPage());	 
	display.hibernate();
}