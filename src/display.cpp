#include <WiFiProv.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "display.h"
#include "config.h"

#if DISPLAY_PANEL == PANEL_213

// ---------- 2.13" panel (250 x 122) ----------

GxEPD2_BW<GxEPD2_213_BN, GxEPD2_213_BN::HEIGHT> display(
  GxEPD2_213_BN(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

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

void drawTestPattern() {
  display.fillRect(20, 20, 60, 60, GxEPD_BLACK);
}

void drawLayout() {
  display.setFont(&FreeMonoBold9pt7b);
  drawText(10, 14, "Days together");
  display.setFont(&FreeMonoBold12pt7b);
  drawText(10, 42, "352", 2);
  drawHeart(222, 24, 6);
  display.drawFastHLine(10, 50, 230, GxEPD_BLACK);

  display.setFont(&FreeMonoBold9pt7b);
  drawText(10, 66, "Visit in 15 days");
  drawText(10, 80, "Her time 9:41 PM");
  drawText(10, 98, "Thinking about you");
  drawText(10, 116, "Updated 9:14 PM");
}

void connectDisplay() {
  display.init(SERIAL_BAUD);
  display.setRotation(1);     // 250 x 122
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
#if DISPLAY_TEST
    drawTestPattern();
#else
    drawLayout();
#endif
  } while (display.nextPage());
  display.hibernate();
}

#else


GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(
  GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

// ---------- Mock data (replace later with fetched data) ----------

const int   DAYS_TOGETHER = 352;
const int   DAYS_TO_VISIT = 15;
const char *UPDATED_AT    = "9:14 PM";

const char *NOTES[] = {
  "Thinking about you today.",
  "Can't wait to see you soon.",
  "You make every day better.",
  "Fifteen days closer to you.",
  "You're my favorite person.",
  "Miss your face. Love you.",
};
const int NOTE_COUNT = sizeof(NOTES) / sizeof(NOTES[0]);

struct Movie { const char *title; const char *mine; const char *hers; };
const Movie MOVIES[] = {
  {"Spirited Away",        "9",   "9.5"},
  {"La La Land",           "8",   "9"},
  {"Your Name",            "9",   "8.5"},
  {"The Princess Bride",   "8.5", "8"},
  {"Howl's Moving Castle", "9",   "9"},
  {"Paddington 2",         "8",   "8.5"},
};
const int MOVIE_COUNT     = sizeof(MOVIES) / sizeof(MOVIES[0]);
const int MOVIES_PER_PAGE = 7;
const int MOVIE_PAGES     = (MOVIE_COUNT + MOVIES_PER_PAGE - 1) / MOVIES_PER_PAGE;

// Screens: 0 = main, 1 = photo, 2.. = movie pages
const int SCREEN_COUNT = 2 + MOVIE_PAGES;

static int currentScreen = 0;
static int noteIndex = 0;
static unsigned long lastChange = 0;

// ---------- Drawing helpers ----------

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

void drawTextRight(int16_t xr, int16_t y, const char *str, int16_t size = 1) {
  display.setTextSize(size);
  int16_t tbx, tby; uint16_t tbw, tbh;
  display.getTextBounds(str, 0, y, &tbx, &tby, &tbw, &tbh);
  display.setCursor(xr - tbx - tbw, y);
  display.print(str);
}

// Greedy word wrap into lines[][20]. Returns the number of lines used.
int wrapText(const char *s, int maxChars, char lines[][20], int maxLines) {
  int n = 0, len = 0;
  char cur[20];
  const char *p = s;
  while (*p && n < maxLines) {
    while (*p == ' ') p++;
    int full = 0;
    while (p[full] && p[full] != ' ') full++;
    if (!full) break;
    int wl = full > maxChars ? maxChars : full;
    if (len == 0) {
      memcpy(cur, p, wl); len = wl;
    } else if (len + 1 + wl <= maxChars) {
      cur[len++] = ' '; memcpy(cur + len, p, wl); len += wl;
    } else {
      cur[len] = 0; strcpy(lines[n++], cur);
      if (n >= maxLines) { len = 0; break; }
      memcpy(cur, p, wl); len = wl;
    }
    p += full;
  }
  if (len > 0 && n < maxLines) { cur[len] = 0; strcpy(lines[n++], cur); }
  return n;
}

void drawDottedHLine(int16_t x, int16_t y, int16_t w) {
  for (int16_t i = 0; i < w; i += 4) display.drawPixel(x + i, y, GxEPD_BLACK);
}

void drawPageDots() {
  int16_t x = 380 - (SCREEN_COUNT - 1) * 14;
  for (int i = 0; i < SCREEN_COUNT; i++) {
    if (i == currentScreen) display.fillCircle(x + i * 14, 284, 3, GxEPD_BLACK);
    else                    display.drawCircle(x + i * 14, 284, 3, GxEPD_BLACK);
  }
}

// Moon and hills scene that scales to any rectangle. Replace with drawBitmap() later.
void drawPhotoPlaceholder(int16_t x, int16_t y, int16_t w, int16_t h) {
  display.drawRoundRect(x, y, w, h, 6, GxEPD_BLACK);
  display.fillCircle(x + w * 28 / 100, y + h * 28 / 100, h * 11 / 100, GxEPD_BLACK);
  display.fillTriangle(x + w * 5 / 100,  y + h - 3,
                       x + w * 30 / 100, y + h * 58 / 100,
                       x + w * 55 / 100, y + h - 3, GxEPD_BLACK);
  display.fillTriangle(x + w * 35 / 100, y + h - 3,
                       x + w * 65 / 100, y + h * 52 / 100,
                       x + w * 95 / 100, y + h - 3, GxEPD_BLACK);
  display.fillCircle(x + w * 75 / 100, y + h * 18 / 100, 2, GxEPD_BLACK);
  display.fillCircle(x + w * 88 / 100, y + h * 38 / 100, 1, GxEPD_BLACK);
  display.fillCircle(x + w * 58 / 100, y + h * 12 / 100, 1, GxEPD_BLACK);
}

// ---------- Screens ----------

void drawMainScreen(const char *note) {
  char buf[32];
  display.drawRoundRect(4, 4, 392, 292, 10, GxEPD_BLACK);

  // Header: counter and heart
  display.setFont(&FreeMonoBold9pt7b);
  drawText(20, 28, "Days together");
  display.setFont(&FreeMonoBold12pt7b);
  snprintf(buf, sizeof(buf), "%d", DAYS_TOGETHER);
  drawText(20, 86, buf, 3);
  drawHeart(340, 45, 10);
  display.drawFastHLine(20, 100, 360, GxEPD_BLACK);

  // Next visit pill
  display.drawRoundRect(20, 112, 360, 52, 16, GxEPD_BLACK);
  display.setFont(&FreeMonoBold9pt7b);
  drawText(40, 143, "Next visit in");
  display.setFont(&FreeMonoBold12pt7b);
  snprintf(buf, sizeof(buf), "%d days", DAYS_TO_VISIT);
  drawTextRight(360, 144, buf);

  // Note, wrapped, with a small heart
  display.drawFastHLine(20, 178, 360, GxEPD_BLACK);
  drawHeart(32, 190, 5);
  char lines[3][20];
  int n = wrapText(note, 16, lines, 3);
  display.setFont(&FreeMonoBold12pt7b);
  for (int i = 0; i < n; i++) drawText(20, 224 + i * 22, lines[i]);

  // Photo window
  drawPhotoPlaceholder(266, 184, 114, 84);

  // Footer
  display.setFont(&FreeMonoBold9pt7b);
  snprintf(buf, sizeof(buf), "Updated %s", UPDATED_AT);
  drawText(20, 288, buf);
  drawPageDots();
}

void drawPhotoScreen() {
  drawPhotoPlaceholder(10, 10, 380, 280);
}

void drawMovieScreen(int page) {
  char buf[40];
  display.drawRoundRect(4, 4, 392, 292, 10, GxEPD_BLACK);

  display.setFont(&FreeMonoBold12pt7b);
  drawText(20, 34, "Movie nights");
  drawHeart(360, 22, 6);

  display.setFont(&FreeMonoBold9pt7b);
  drawText(20, 66, "Title");
  drawTextRight(320, 66, "Me");
  drawTextRight(372, 66, "Her");
  display.drawFastHLine(20, 72, 360, GxEPD_BLACK);

  int first = page * MOVIES_PER_PAGE;
  for (int i = 0; i < MOVIES_PER_PAGE && first + i < MOVIE_COUNT; i++) {
    const Movie &m = MOVIES[first + i];
    int16_t y = 96 + i * 24;
    // Truncate long titles to 22 characters
    strncpy(buf, m.title, 22); buf[22] = 0;
    if (strlen(m.title) > 22) { buf[20] = '.'; buf[21] = '.'; }
    drawText(20, y, buf);
    drawTextRight(320, y, m.mine);
    drawTextRight(372, y, m.hers);
    drawDottedHLine(20, y + 7, 360);
  }

  snprintf(buf, sizeof(buf), "%d movies watched", MOVIE_COUNT);
  drawText(20, 288, buf);
  drawPageDots();
}

// ---------- Screen control ----------

void showScreen(int index) {
  static bool firstInit = true;
  display.init(SERIAL_BAUD, firstInit, 2, false);   // 2 ms reset pulse, as in the working example
  firstInit = false;
  display.setRotation(0);                           // 400 x 300

  currentScreen = index;
  const char *note = NOTES[noteIndex % NOTE_COUNT]; // picked once, outside the page loop
  if (index == 0) noteIndex++;                      // later: use days-together % NOTE_COUNT

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    //if (index == 0)      drawMainScreen(note);
    //else if (index == 1) drawPhotoScreen();
    //else if(index == 2) drawMovieScreen(index - 2);
  } while (display.nextPage());
  display.hibernate();
  lastChange = millis();
}

void connectDisplay() {
  showScreen(3);
}

void nextScreen() {
  showScreen((currentScreen + 1) % SCREEN_COUNT);
}

void displayTick() {
  while (Serial.available()) {
    if (Serial.read() == 'n') nextScreen();         // keyboard stand-in for the button
  }
  if (millis() - lastChange >= AUTO_CYCLE_MS) nextScreen();
}
#endif
