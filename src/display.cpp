#include "display.h"
#include "config.h"
#include "data.h"
#include "net.h"

static OnBoardData data;

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

bool decodeRLEFile(const char *path, uint8_t *out, int width, int height) {
  File f = LittleFS.open(path, "r");
  if (!f) { Serial.printf("missing %s\n", path); return false; }

  int stride = (width + 7) / 8;
  memset(out, 0, stride * height);

  size_t total = (size_t)width * height, pos = 0;
  uint8_t rec[3];
  while (pos < total && f.read(rec, 3) == 3) {
    uint16_t count = rec[0] | (rec[1] << 8);
    uint8_t color = rec[2];
    for (uint16_t i = 0; i < count && pos < total; i++, pos++) {
      if (color) {
        int x = pos % width, y = pos / width;
        out[y * stride + x / 8] |= (0x80 >> (x % 8));
      }
    }
  }
  f.close();
  return pos == total;
}
void drawImage() {
	static uint8_t out[1300];
	OnBoardData data = getData();
	int i = 0;
	int j = 0;
	for(OnBoardDataImage image: data.images) {
	  
		if (LittleFS.exists(image.id)) {
		  Serial.printf("Image exist %s\n", image.id);
		} else {
		   fetchImage(image.path, image.id);
		}

		decodeRLEFile(image.id.c_str(), out, 100, 100);
		display.drawBitmap((i * 120) + 20, (j * 120) + 20, out, 100, 100, GxEPD_BLACK);
		i++;
		if(i%3 == 0) {
			j++;
			i = 0;
		}
	}
}
void drawTest() {
	display.setTextColor(GxEPD_BLACK);
	
	display.setFont(&FreeMono9pt7b);  
	display.setCursor(200, 20);
	display.print("FreeSans 9pt");
	display.setFont(&FreeMonoBold9pt7b);  
	display.setCursor(200, 40);
	display.print("FreeSansBold 9pt");

	display.setFont(&FreeMono12pt7b);  
	display.setCursor(200, 60);
	display.print("FreeSans 12pt");
	display.setFont(&FreeMonoBold12pt7b);  
	display.setCursor(200, 90);
	display.print("FreeSansBold 12");
	
	display.setFont(&FreeMono18pt7b);  
	display.setCursor(200, 120);
	display.print("FreeSans 18");
	display.setFont(&FreeMonoBold18pt7b);  
	display.setCursor(200, 150);
	display.print("FreeSansB");
	
	display.setFont(&FreeMono24pt7b);  
	display.setCursor(200, 190);
	display.print("FreeSans");
	display.setFont(&FreeMonoBold24pt7b);  
	display.setCursor(200, 230);
	display.print("FreeSan");
}

void drawText(const GFXfont* font, int16_t x, int16_t y, const String& text, uint8_t size = 1) {
  display.setFont(font);          
  display.setTextSize(size);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(false);
  display.setCursor(x, y);
  display.print(text);
}

void drawHeader() {
	drawText(&FreeMono9pt7b, 10, 20, "Days togther");
	drawText(&FreeMonoBold24pt7b, 15, 60, "352", 1.5);
}

void drawFooter() {
	drawText(&FreeMono9pt7b, 10, 250, data.notes[0]);
}

void drawBorders() {
	display.drawRoundRect(0,0, 400, 300, 10, GxEPD_BLACK);
	display.drawLine(0, 75, 400, 75, GxEPD_BLACK);
	display.drawLine(0, 225, 400, 225, GxEPD_BLACK);
	display.drawRect(250, 0, 75, 75, GxEPD_BLACK);

}

void connectDisplay() { 
	static bool first = true;
	data = getData();
	
	display.init(SERIAL_BAUD, first, 2, false);
	first = false;
	display.setRotation(0);
	display.setFullWindow();
	display.firstPage();
	
	do {
		display.fillScreen(GxEPD_WHITE);
		drawBorders();
		drawHeader();
		drawFooter();

	} while (display.nextPage());	 
	display.hibernate();
}
