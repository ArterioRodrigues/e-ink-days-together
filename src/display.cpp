#include "display.h"
#include "config.h"
#include "data.h"
#include "net.h"
#include "image-rle.h"

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void connectDisplay() { 
	static bool first = true;
	static uint8_t out[1300];
	
	OnBoardData data = getData();
	
	display.init(SERIAL_BAUD, first, 2, false);
	first = false;
	display.setRotation(0);
	display.setFullWindow();
	display.firstPage();
	
	do {
	  display.fillScreen(GxEPD_WHITE);
	  int i = 0;
	  int j = 0
	  for(OnBoardDataImage image: data.images) {
	    fetchImage(image.path, image.id);
	    decodeRLEFile(image.id.c_str(), out, 100, 100);
	  
	    display.drawBitmap((i * 120) + 20, (j * 120) + 20, out, 100, 100, GxEPD_BLACK);
		i++;
		if(i%3 == 0)
			j++;
	  }
	} while (display.nextPage());	 
	display.hibernate();
}