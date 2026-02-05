#include <Wire.h>
#include "Adafruit_SGP30.h"

#ifndef SENSOR_GAS_H
#define SENSOR_GAS_H  

void sensorGas_init();
bool sensorGas_read(uint16_t &eco2, uint16_t &tvoc);
void sensorGas_on();
void sensorGas_off();

#endif

//Den här delen kontrolerar gas sensor och hur kommer de att reagera. De koden me sensor gas read som kommer att gicka information till den koden i Senso.ino och hjälpa att printa