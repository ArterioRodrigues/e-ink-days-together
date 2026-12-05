#include "littleFS.h"

void connectLittleFS() {
  if (!LittleFS.begin(true)) {
    Serial.println("Mount failed");
    return;
  }

  Serial.println("Formatting LittleFS...");
  if (LittleFS.format()) {
    Serial.println("Format complete!");
  } else {
    Serial.println("Format failed!");
  }
}