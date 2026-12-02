#include "data.h"
#include "pch.h"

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
OnBoardData getData() {
  OnBoardData data;

  File file = LittleFS.open("/data/data.json", "r");

  JsonDocument doc;
  deserializeJson(doc, file);
  file.close();

  data.version = doc["version"].as<int>();
  data.nextVisitDate = doc["nextVisitDate"].as<[String[]]>();
  data.nextVisitDate = doc["firstDate"].as<[String[]]>();

  for (JsonVariant v : doc["notes"].as<JsonArray>()) {
    data.notes.push_back(v.as<String>());
  }

  for (JsonArray innerArray : doc["movies"].as<JsonArray>()) {
    std::vector<String> movieRow;
    for (JsonVariant item : innerArray) {
      movieRow.push_back(item.as<String>());
    }
    data.movies.push_back(movieRow);
  }

  for (JsonArray image : doc["images"].as<JsonArray>()) {
    std::vector<OnBoardDataImage> imageRow;
    for (JsonVariant item : image) {
      imageRow.push_back(item.as<String>());
    }
    data.movies.push_back(imageRow);
  }

  return data;
}
