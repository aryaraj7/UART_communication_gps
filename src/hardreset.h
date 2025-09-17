#ifndef HARDRESET_H
#define HARDRESET_H

#include <Arduino.h>

struct ModuleConfig {
    int txPin;
    int rxPin;
    int resetPin;
    int powerPin;
    unsigned long baudRate;
};

extern ModuleConfig neoway;

extern bool powerDone;
extern bool resetDone;

void initPowerPins();
void updatePowerSequence();

#endif
