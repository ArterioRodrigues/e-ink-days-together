#include "net.h"
#include "config.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>



bool fetchData() {
	WiFiClientSecure client;
	client.setInsecure();

	HTTPClient http;
	http.begin(client, URL);

	int code = http.GET();
	Serial.printf("HTTP code: %d\n", code);
	if (code != 200) {
	http.end();
	return false;
	}

	String payload = http.getString();
	http.end();
	Serial.println(payload);

	JsonDocument doc;
	DeserializationError err = deserializeJson(doc, payload);
	if (err) {
	Serial.print("JSON parse failed: ");
	Serial.println(err.c_str());
	return false;
	}

	serializeJsonPretty(doc, Serial);
	Serial.println();
	return true;
}

void connectWiFi() {
	WiFi.begin(WIFI_SSID, WIFI_PASS);
	while (WiFi.status() != WL_CONNECTED) delay(500);
}