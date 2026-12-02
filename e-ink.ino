#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "config.h"



void checkForUpdate() {
  WiFiClientSecure client;
  client.setInsecure();   // fine for testing; pin a CA cert before you ship

  HTTPClient http;
  http.begin(client, FW_INFO_URL);
  if (http.GET() != 200) { http.end(); return; }

  JsonDocument doc;
  deserializeJson(doc, http.getString());
  http.end();

  if ((int)doc["version"] > FW_VERSION) {
    httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);   // GitHub URLs redirect
    httpUpdate.update(client, doc["url"].as<const char *>());       // reboots on success
  }
}
const unsigned long POLL_MS = 60000;   // test: check every minute. Real use: hours.

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(
  GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

const int MAX_ITEMS = 8;
String items[MAX_ITEMS];
int itemCount = 0;
int shownVersion = 0;
unsigned long lastPoll = 0;

void drawList() {
  static bool first = true;
  display.init(SERIAL_BAUD, first, 2, false);
  first = false;
  display.setRotation(0);
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    display.drawRoundRect(4, 4, 392, 292, 10, GxEPD_BLACK);

    display.setFont(&FreeMonoBold12pt7b);
    display.setCursor(20, 40);
    display.print("Our list v2");
    display.drawFastHLine(20, 52, 360, GxEPD_BLACK);

    for (int i = 0; i < itemCount; i++) {
      int y = 90 + i * 32;
      display.fillCircle(28, y - 5, 4, GxEPD_BLACK);
      display.setCursor(44, y);
      display.print(items[i]);
    }

    display.setFont(&FreeMonoBold9pt7b);
    display.setCursor(20, 286);
    display.printf("version %d", shownVersion);
  } while (display.nextPage());
  display.hibernate();
}

// Returns true if the JSON was valid and newer than what's on screen
bool applyJson(const String &body) {
  JsonDocument doc;
  if (deserializeJson(doc, body)) { Serial.println("bad JSON, keeping old data"); return false; }
  if (!doc["version"].is<int>() || !doc["items"].is<JsonArray>()) return false;
  int v = doc["version"];
  if (v == shownVersion) { Serial.println("no change"); return false; }
  itemCount = 0;
  for (JsonVariant it : doc["items"].as<JsonArray>())
    if (itemCount < MAX_ITEMS) items[itemCount++] = it.as<String>();
  shownVersion = v;
  return true;
}

void checkForData() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    unsigned long t = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t < 15000) delay(250);
    if (WiFi.status() != WL_CONNECTED) { Serial.println("offline, keeping cache"); return; }
  }
  WiFiClientSecure client;
  client.setInsecure();                              // test only
  HTTPClient http;
  // The ?t= part usually bypasses GitHub's ~5 min cache while testing
  http.begin(client, String(DATA_URL) + "?t=" + String(millis()));
  int code = http.GET();
  Serial.printf("HTTP %d\n", code);
  if (code == 200) {
    String body = http.getString();
    if (applyJson(body)) {
      File f = LittleFS.open("/data.json", "w");
      f.print(body);
      f.close();
      drawList();
    }
  }
  http.end();
  
}

void setup() {
  Serial.begin(115200);
  LittleFS.begin(true);
  if (LittleFS.exists("/data.json")) {                // show the cached copy right away
    File f = LittleFS.open("/data.json", "r");
    if (applyJson(f.readString())) drawList();
    f.close();
  }
  checkForData();
  lastPoll = millis();
}

void loop() {
  if (millis() - lastPoll >= POLL_MS) {
    lastPoll = millis();
    checkForData();
    checkForUpdate();
  }
}
