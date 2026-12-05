#include "net.h"
#include "config.h"

static int currentDataVersion = DATA_VERSION;
String fetch(String url) {

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, String(url));
  int code = http.GET();
  if (code != 200) {
    Serial.printf("%s HTTP code: %d\n", url.c_str(), code);
    http.end();
    return "";
  }
  
  Serial.printf("Fetched Succesfully %s\n", url.c_str());
  String payload = http.getString();
  http.end();
  return payload;
}

bool applyJson(const String &body) {
  JsonDocument doc;

  if (deserializeJson(doc, body)) {
    Serial.println("bad JSON, keeping old data");
    return false;
  }

  if (!doc["version"].is<int>()) {
    Serial.println("JSON, structure not as expected ");
    return false;
  }

  int version = doc["version"];
  if (version == currentDataVersion) {
    Serial.println("No change to data.json");
    return false;
  }
  
  currentDataVersion = version;
  return true;
}

void checkForUpdate() {
  String payload = fetch(FW_INFO_URL);
  
  JsonDocument doc;
  deserializeJson(doc, payload);

  if ((int)doc["version"] > FW_VERSION) {
	WiFiClientSecure client;
    client.setInsecure();
	
    httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    httpUpdate.update(client, doc["url"].as<const char *>());
  }
  
  Serial.println("No change to FW");
}

void checkForData() {
  String payload = fetch(String(DATA_URL) + "?t=" + String(millis()));
  if (!applyJson(payload)) {
    return;
  }
  
  File file = LittleFS.open("/data.json", "w");
  file.print(payload);
  file.close();
}

void fetchImage(String path, String filename) {
  String payload = fetch(String(IMAGES_URL) + String(path));
  
  File file = LittleFS.open(filename, "w");
  file.print(payload);
  file.close();
}

void connectNetwork() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED)
    delay(500);

  checkForData();
}
