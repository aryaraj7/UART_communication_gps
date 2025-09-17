#include "gps.h"
#include "hardreset.h"

static const char* gpsCommands[] = {
    "AT",
    "ATI",
    "AT$MYGMR",
    "AT+GMR",
    "AT+CSQ",
    "AT$MYGPSPWR=1",
    "AT$MYGPSPOS=0,0",
    "AT$MYGPSPOS=0,1"
};

static int cmdIndex = 0;
static bool waitingResponse = false;
static unsigned long cmdTimer = 0;
static const unsigned long responseTimeout = 1000;

void gpsInit() {
    cmdIndex = 0;
    waitingResponse = false;
}

void gpsUpdate() {
    if (!resetDone) return; // only after reset

    if (!waitingResponse && cmdIndex < (int)(sizeof(gpsCommands)/sizeof(gpsCommands[0]))) {
        Serial2.println(gpsCommands[cmdIndex]);
        Serial.print(">> Sent: ");
        Serial.println(gpsCommands[cmdIndex]);
        waitingResponse = true;
        cmdTimer = millis();
    }

    if (waitingResponse) {
        if (Serial2.available()) {
            String resp = Serial2.readStringUntil('\n');
            resp.trim();
            if (resp.length() > 0) {
                Serial.print("<< Resp: ");
                Serial.println(resp);

                if (resp.indexOf("OK") != -1 || resp.indexOf("0,") != -1) {
                    cmdIndex++;
                    waitingResponse = false;
                }
            }
        }
        if (millis() - cmdTimer > responseTimeout) {
            Serial.println("!! Timeout, retrying same command");
            waitingResponse = false; // retry same
        }
    }
}
