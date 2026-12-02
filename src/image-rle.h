#pragma once
#include "pch.h"

struct RLE {
  uint16_t count;
  uint8_t color;
};

void decompressRLE(const RLE *compressed, size_t compressedSize, uint8_t *output, size_t width, size_t height);
