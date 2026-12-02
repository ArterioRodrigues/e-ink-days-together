#include "data.h"
#include "pch.h"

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

  for (JsonObject image : doc["images"].as<JsonArray>()) {
    OnBoardDataImage imageRow;
    for (JsonPair kv : image) {
      
	  imageRow[kv.key().c_str()] = kv.value();
    }
    data.movies.push_back(imageRow);
  }

  return data;
}
