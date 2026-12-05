#include "display.h"
#include "config.h"
#include "data.h"
#include "net.h"


static OnBoardData data;

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

static const int ICON_W = 75, ICON_H = 75;
static uint8_t iconBuf[((ICON_W + 7) / 8) * ICON_H];
static String noteOfDay;

// ---------- RLE decoder (unchanged) ----------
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

// ---------- Dashed shapes (unchanged) ----------
void drawDashedLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                    uint8_t dash = 4, uint8_t gap = 3, uint16_t color = GxEPD_BLACK) {
  int16_t dx = x1 - x0, dy = y1 - y0;
  float len = sqrtf((float)dx * dx + (float)dy * dy);
  if (len == 0) return;
  float ux = dx / len, uy = dy / len;
  for (float t = 0; t < len; t += dash + gap) {
    float e = min(t + dash, len);
    display.drawLine(x0 + ux * t, y0 + uy * t, x0 + ux * e, y0 + uy * e, color);
  }
}

void drawDashedRect(int16_t x, int16_t y, int16_t w, int16_t h,
                    uint8_t dash = 4, uint8_t gap = 3, uint16_t color = GxEPD_BLACK) {
  drawDashedLine(x,         y,         x + w - 1, y,         dash, gap, color);
  drawDashedLine(x,         y + h - 1, x + w - 1, y + h - 1, dash, gap, color);
  drawDashedLine(x,         y,         x,         y + h - 1, dash, gap, color);
  drawDashedLine(x + w - 1, y,         x + w - 1, y + h - 1, dash, gap, color);
}

// ---------- Text helpers ----------
void drawText(const GFXfont* font, int16_t x, int16_t y, const String& text, uint8_t size = 1) {
  display.setFont(font);
  display.setTextSize(size);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(false);
  display.setCursor(x, y);
  display.print(text);
}

static void drawTextRight(const GFXfont* font, int16_t rightX, int16_t y, const String& text) {
  int16_t x1, y1; uint16_t w, h;
  display.setFont(font);
  display.setTextSize(1);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  drawText(font, rightX - (int16_t)w, y, text);
}

// Shortens text with "..." so it fits in maxW pixels
static String fitText(const GFXfont* font, const String& s, int16_t maxW) {
  int16_t x1, y1; uint16_t w, h;
  display.setFont(font);
  display.setTextSize(1);
  display.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
  if (w <= maxW) return s;
  for (int n = s.length() - 1; n > 0; n--) {
    String t = s.substring(0, n) + "...";
    display.getTextBounds(t, 0, 0, &x1, &y1, &w, &h);
    if (w <= maxW) return t;
  }
  return "";
}

// Word-wraps text into up to maxLines lines, starting at (x, y)
static void drawWrapped(const GFXfont* font, int16_t x, int16_t y, int16_t maxW,
                        int16_t lineH, const String& text, int maxLines) {
  int16_t x1, y1; uint16_t w, h;
  display.setFont(font);
  display.setTextSize(1);
  String cur;
  int lines = 0, idx = 0, len = text.length();
  while (idx < len && lines < maxLines) {
    int sp = text.indexOf(' ', idx);
    if (sp < 0) sp = len;
    String word = text.substring(idx, sp);
    String trial = cur.length() ? cur + " " + word : word;
    display.getTextBounds(trial, 0, 0, &x1, &y1, &w, &h);
    if (w > maxW && cur.length()) {
      drawText(font, x, y + lines * lineH, cur);
      lines++;
      cur = word;
    } else {
      cur = trial;
    }
    idx = sp + 1;
  }
  if (cur.length() && lines < maxLines) drawText(font, x, y + lines * lineH, cur);
}

// ---------- Time helpers ----------
// Needs NTP. Call configTime(0, 0, "pool.ntp.org") after WiFi connects.
static long nowSec() { return (long)time(nullptr); }
static bool timeKnown() { return nowSec() > 1700000000L; }
static long daysSince(long sec) { return (nowSec() - sec) / 86400; }
static long daysUntil(long sec) {
  long d = sec - nowSec();
  return d < 0 ? -1 : (d + 86399) / 86400;   // -1 means the date has passed
}
static void formatDate(long sec, const char* fmt, char* out, size_t n) {
  time_t t = (time_t)sec;
  struct tm tmv;
  gmtime_r(&t, &tmv);
  strftime(out, n, fmt, &tmv);
}
// Converts a date stored as a number or as a String of digits to Unix seconds
template <typename T>
static long toSec(const T& v) { return (long)v; }

static long toSec(const String& s) { return atol(s.c_str()); }
// ---------- Screens ----------
void drawHome() {
  bool haveTime = timeKnown();

  // Icon with dashed frame
  drawDashedRect(6, 6, 83, 83);
  display.drawBitmap(10, 10, iconBuf, ICON_W, ICON_H, GxEPD_BLACK);

  // Days together
  long firstSec = toSec(data.firstDate);
  char buf[40];
  drawText(&FreeMonoBold9pt7b, 104, 20, "DAYS TOGETHER");
  drawText(&FreeMonoBold24pt7b, 104, 62, haveTime ? String(daysSince(firstSec)) : String("--"));
  formatDate(firstSec, "since %b %d, %Y", buf, sizeof(buf));
  drawText(&FreeMono9pt7b, 104, 84, buf);

  drawDashedLine(8, 100, 392, 100);

  // Next visit
  long nextSec = toSec(data.nextVisitDate); 
  drawText(&FreeMonoBold9pt7b, 8, 120, "NEXT VISIT");
  formatDate(nextSec, "%a, %b %d", buf, sizeof(buf));
  drawText(&FreeMono9pt7b, 8, 138, buf);

  long until = daysUntil(nextSec);
  String countdown;
  if (!haveTime)        countdown = "--";
  else if (until < 0)   countdown = "Date passed";
  else if (until == 0)  countdown = "Visit day!";
  else                  countdown = "in " + String(until) + (until == 1 ? " day" : " days");
  drawTextRight(&FreeMonoBold18pt7b, 392, 140, countdown);

  // Note of the day
  drawDashedRect(8, 156, 384, 92);
  drawText(&FreeMonoBold9pt7b, 18, 176, "NOTE OF THE DAY");
  drawWrapped(&FreeMono12pt7b, 18, 196, 364, 20, noteOfDay, 3);

  // Footer: most recent movie and its two ratings
  display.fillRect(8, 256, 384, 1, GxEPD_BLACK);
  size_t nm = data.movies.size();
  if (nm > 0) {
    const auto& last = data.movies[nm - 1];
    drawText(&FreeMono9pt7b, 8, 280, fitText(&FreeMono9pt7b, "Last movie night: " + last[0], 280));
    drawTextRight(&FreeMonoBold9pt7b, 392, 280, last[1] + " / " + last[2]);
  }
}

void drawMovies() {
  size_t n = data.movies.size();

  // Title and count
  drawText(&FreeMonoBold18pt7b, 12, 28, "Movie nights");
  char cnt[24];
  snprintf(cnt, sizeof(cnt), "%u watched", (unsigned)n);
  drawTextRight(&FreeMono9pt7b, 388, 26, cnt);
  display.fillRect(12, 36, 376, 2, GxEPD_BLACK);

  // Column headers
  drawText(&FreeMonoBold9pt7b, 12, 58, "LATEST FIRST");
  drawTextRight(&FreeMonoBold9pt7b, 332, 58, "YOU");
  drawTextRight(&FreeMonoBold9pt7b, 388, 58, "ME");

  // Eight most recent rows, newest first, separated by dashed lines
  const int ROWS = 8;
  for (int r = 0; r < ROWS && (size_t)r < n; r++) {
    size_t idx = n - 1 - r;
    int top = 64 + r * 23;
    drawText(&FreeMono9pt7b, 12, top + 16, fitText(&FreeMono9pt7b, data.movies[idx][0], 260));
    drawTextRight(&FreeMonoBold9pt7b, 332, top + 16, data.movies[idx][1]);
    drawTextRight(&FreeMonoBold9pt7b, 388, top + 16, data.movies[idx][2]);
    drawDashedLine(12, top + 22, 388, top + 22);
  }
}

// ---------- Entry point ----------
void connectDisplay(bool showMovies) {
  static bool first = true;
  data = getData();

  // Pick a random 75x75 icon and decode it once, before the page loop
  static int icons[64];
  int nIcons = 0;
  for (size_t i = 0; i < data.images.size() && nIcons < 64; i++) {
    if (data.images[i].width == ICON_W && data.images[i].height == ICON_H) icons[nIcons++] = i;
  }
  if (nIcons > 0) {
    const auto& image = data.images[icons[random((long)nIcons)]];
    if (!LittleFS.exists(image.id)) fetchImage(image.path, image.id);
    decodeRLEFile(image.id.c_str(), iconBuf, ICON_W, ICON_H);
  }

  // Pick a random note once per refresh
  size_t nn = data.notes.size();
  noteOfDay = nn ? data.notes[random((long)nn)] : String("");

  display.init(SERIAL_BAUD, first, 2, false);
  first = false;
  display.setRotation(0);
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    if (showMovies) drawMovies();
    else            drawHome();
  } while (display.nextPage());
  display.hibernate();
}