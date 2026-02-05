#include "flamesensor.h"
#include <Arduino.h>

bool flameActive = false;

void sensorFlame_init() {
  pinMode(PIN_FLAME, INPUT);
}

void sensorFlame_on()  { flameActive = true; }
void sensorFlame_off() { flameActive = false; }

bool sensorFlame_read() {
  if (!flameActive) return false;
  return digitalRead(PIN_FLAME) == LOW;  
}


// Allt den här delen kommer att controlera hur den flamer sensor visar upp när de känns någon flame kommer att säga 
// att de flame sensor som visar att flame är true och gicka den till den respektiva koden