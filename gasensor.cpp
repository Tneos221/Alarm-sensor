#include "gasensor.h"
#include <Arduino.h>

bool gasActive = false;
static Adafruit_SGP30 sgp;
static bool sgpActive = false;


void sensorGas_init() {
  if (!sgp.begin()) {
    Serial.println("SGP30 not found");
    sgpActive = false;
    return;
  }
  sgpActive = true;
}


void sensorGas_on()  { gasActive = true; }
void sensorGas_off() { gasActive = false; }
// Säger när är de på och när är de inte 

bool sensorGas_read(uint16_t &eco2, uint16_t &tvoc) {
  if (!sgpActive) return false;
  if (!sgp.IAQmeasure()) {
    Serial.println("SGP30 measurement failed");
    return false;
  }
// printa hur mycke gas de finns i luften
  eco2 = sgp.eCO2;
  tvoc = sgp.TVOC;

  return true;
}

//Den delen som finns här var den jobbiga delen i min projekt som sen fick jag en problem som jag kunde inte sölva 
