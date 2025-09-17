#include <Arduino.h>
#include "hardreset.h"
#include "gps.h"

void setup() {
    Serial.begin(115200);
    Serial2.begin(neoway.baudRate, SERIAL_8N1, neoway.rxPin, neoway.txPin);

    Serial.println("\nSystem Booting...");
    initPowerPins();
    gpsInit();
}

void loop() {
    updatePowerSequence();  // handle power/reset
    gpsUpdate();            // handle gps commands
}
