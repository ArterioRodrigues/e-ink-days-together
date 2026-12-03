#pragma once
#include "pch.h"

struct RLE {
  uint16_t count;
  uint8_t color;
};

bool decodeRLEFile(const char *path, uint8_t *out, int width, int height);