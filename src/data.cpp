#include "data.h"
#include "pch.h"

OnBoardData getData() {
  OnBoardData data;

  File file = LittleFS.open("/data/data.json", "r");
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