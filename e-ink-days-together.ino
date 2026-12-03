#include "src/config.h"
#include "src/pch.h"
#include "src/net.h"
#include "src/display.h"

unsigned long lastPoll = 0;

void setup() {
    Serial.begin(SERIAL_BAUD);

    LittleFS.begin(true);
    connectNetwork();
    connectDisplay();

    lastPoll = millis();
}

void loop() {
    if (millis() - lastPoll >= POLL_MS) {
        checkForData();
        checkForUpdate(); 

        lastPoll = millis();
    }
}
