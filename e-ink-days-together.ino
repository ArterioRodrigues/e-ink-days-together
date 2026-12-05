#include "src/config.h"
#include "src/pch.h"
#include "src/net.h"
#include "src/display.h"
#include "src/littleFS.h"

unsigned long lastPoll = 0;

void setup() {
    Serial.begin(SERIAL_BAUD);

    connectLittleFS();
    connectNetwork();
    connectDisplay();

    lastPoll = millis();
}

void loop() {
    if (millis() - lastPoll >= POLL_MS) {
        checkForData();
        checkForUpdate();
        connectDisplay();
        lastPoll = millis();
    }
}
