#include "data.h"
#include "pch.h"

void dumpData(const OnBoardData &data) {
  Serial.println("=== OnBoardData ===");
  Serial.printf("version:       %d\n", data.version);
  Serial.printf("nextVisitDate: %s\n", data.nextVisitDate.c_str());
  Serial.printf("firstDate:     %s\n", data.firstDate.c_str());

  Serial.printf("notes (%u):\n", (unsigned)data.notes.size());
  for (size_t i = 0; i < data.notes.size(); i++) {
    Serial.printf("  [%u] %s\n", (unsigned)i, data.notes[i].c_str());
  }

  Serial.printf("movies (%u):\n", (unsigned)data.movies.size());
  for (size_t i = 0; i < data.movies.size(); i++) {
    Serial.printf("  [%u] ", (unsigned)i);
    for (size_t j = 0; j < data.movies[i].size(); j++) {
      if (j) Serial.print(" | ");
      Serial.print(data.movies[i][j]);
    }
    Serial.println();
  }

  Serial.printf("images (%u):\n", (unsigned)data.images.size());
  for (size_t i = 0; i < data.images.size(); i++) {
    const OnBoardDataImage &img = data.images[i];
    Serial.printf("  [%u] id=%s path=%s %dx%d format=%s\n",
                  (unsigned)i, img.id.c_str(), img.path.c_str(),
                  img.width, img.height, img.format.c_str());
  }
  Serial.println("===================");
}

OnBoardData getData() {
  OnBoardData data;

  File file = LittleFS.open("/data.json", "r");
  if (!file) {
    Serial.println("data.json missing");
    return data;
  }

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, file);
  file.close();
  if (err) {
    Serial.printf("data.json parse error: %s\n", err.c_str());
    return data;
  }

  data.version       = doc["version"].as<int>();
  data.nextVisitDate = doc["nextVisitDate"].as<String>();
  data.firstDate     = doc["firstDate"].as<String>();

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

  for (JsonObject image : doc["images"].as<JsonArray>()) {
    OnBoardDataImage imageRow;
    for (JsonPair kv : image) {
      String key = kv.key().c_str();
      if (key == "width")       imageRow.width  = kv.value().as<int>();
      else if (key == "height") imageRow.height = kv.value().as<int>();
      else if (key == "format")   imageRow.format   = kv.value().as<String>();
      else if (key == "path")   imageRow.path   = kv.value().as<String>();
	  else if (key == "id")   imageRow.id   = kv.value().as<String>();
    }
    data.images.push_back(imageRow);
  }

  return data;
}