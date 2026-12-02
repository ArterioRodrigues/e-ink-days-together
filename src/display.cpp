#include "display.h"
#include "config.h"
#include "data.h"

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void connectDisplay() { 
	OnBoardData data = getData();
	dumpData(data);
	
	static bool first = true;
	display.init(SERIAL_BAUD, first, 2, false);
	first = false;
	display.setRotation(0);
	display.setFullWindow();
	display.firstPage();
	do {
		display.fillScreen(GxEPD_WHITE);
		display.setTextColor(GxEPD_BLACK);
		display.drawRoundRect(4, 4, 392, 292, 10, GxEPD_BLACK);
	} while (display.nextPage());
	display.hibernate();	 
}