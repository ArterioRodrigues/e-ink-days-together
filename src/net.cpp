#include "net.h"
#include "config.h"

String fetch(String url) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, String(url));

  if (http.GET() != 200) {
    Serial.printf("HTTP code: %d\n", http.GET());
    http.end();
    return "";
  }

  String payload = http.getString();
  http.end();
  return payload;
}

void checkForUpdate() {
  String payload = fetch(FW_INFO_URL);

  JsonDocument doc;
  deserializeJson(doc, payload);

  if ((int)doc["version"] > FW_VERSION) {
    httpUpdate.setFollowRedirects(HTTPC_STRICK_FOLLOW_REDIRECTS);
    httpUpdate.update(client, doc["url"].as<const char *>());
  }
}

bool applyJson(const String &body) {
  JsonDocument doc;

  if (deserializeJson(doc, body)) {
    Serial.println("bad JSON, keeping old data");
    return false;
  }

  if (!doc["version"].is<int>() || !doc["items"].is<JsonArray>()) {
    Serial.println("JSON, structure not as expected ");
    return false;
  }

  int version = doc["version"];
  if (version == DATA_VERSION) {
    Serial.println("no change");
    return false;
  }

  return true;
}

void checkForData() {
  String payload = fetch(String(DATA_URL) + "?t=" + String(millis()));
  if (!applyJson(payload)) {
    http.end();
    return;
  }

  File file = LittleFS.open("/data/data.json", "w");
  file.print(payload);
  file.close();

  http.end();
}

void fetchImage(String path) {
  String payload = fetch(String(IMAGES_URL) + String(path));
  JsonDocument doc;
  deserializeJson(doc, payload);

  print(doc);
}

void connectNetwork() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED)
    delay(500);
}
