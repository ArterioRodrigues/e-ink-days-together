#include "image-rle.h"
#include "config.h"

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
