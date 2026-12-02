#include "image-rle.h"
#include "config.h"

void decompressRLE(const RLE *compressed, size_t compressedSize, uint8_t *output, size_t width, size_t height) {
  size_t pixelIndex = 0;
  size_t totalPixels = width * height;

  memset(output, 0, (totalPixels + 7) / 8);

  for (size_t i = 0; i < compressedSize; i++) {

    for (uint16_t j = 0; j < compressed[i].count; j++) {

      if (pixelIndex >= totalPixels)
        return;

      if (compressed[i].color == 1) {
        output[pixelIndex / 8] |= (0x80 >> (pixelIndex % 8));
      }

      pixelIndex++;
    }
  }
}
