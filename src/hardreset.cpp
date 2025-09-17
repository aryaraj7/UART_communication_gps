#include "hardreset.h"

ModuleConfig neoway = {
    .txPin = 17,
    .rxPin = 16,
    .resetPin = 32,
    .powerPin = 33,
    .baudRate = 115200
};

bool powerDone = false;
bool resetDone = false;

static unsigned long timer = 0;
static enum {PWR_IDLE, PWR_ON, PWR_WAIT, RST_PULSE, RST_WAIT, READY} state = PWR_IDLE;

void initPowerPins() {
    pinMode(neoway.resetPin, OUTPUT);
    pinMode(neoway.powerPin, OUTPUT);
    digitalWrite(neoway.resetPin, HIGH);
    digitalWrite(neoway.powerPin, LOW);
    state = PWR_ON;
    timer = millis();
}

void updatePowerSequence() {
    switch(state) {
        case PWR_ON:
            digitalWrite(neoway.powerPin, HIGH);
            if (millis() - timer >= 1000) { // 1s
                digitalWrite(neoway.powerPin, LOW);
                powerDone = true;
                state = RST_PULSE;
                timer = millis();
                Serial.println("Power pulse done");
            }
            break;

        case RST_PULSE:
            digitalWrite(neoway.resetPin, LOW);
            if (millis() - timer >= 50) { // 50ms
                digitalWrite(neoway.resetPin, HIGH);
                state = RST_WAIT;
                timer = millis();
                Serial.println("Reset pulse done");
            }
            break;

        case RST_WAIT:
            if (millis() - timer >= 3000) { // wait 3s
                resetDone = true;
                state = READY;
                Serial.println("Module ready after reset");
            }
            break;

        case READY:
        default:
            break;
    }
}
