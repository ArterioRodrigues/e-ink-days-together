#include "display.h"
#include "config.h"
#include "data.h"
#include "net.h"

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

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
	  for(OnBoardDataImage image: data.images) {
		fetchImage(image.path);
	  }
	} while (display.nextPage());	 
	display.hibernate();
}