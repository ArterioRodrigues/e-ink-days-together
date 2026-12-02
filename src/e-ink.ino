//#include "net.h"
#include "display.h"
#include "config.h"

void setup() {
  Serial.begin(SERIAL_BAUD);
 
  //connectWiFi();
  //fetchData();
  
  connectDisplay();
}

void loop() {}