#ifndef SENSOR_FLAME_H
#define SENSOR_FLAME_H

#define PIN_FLAME 2

void sensorFlame_init();
bool sensorFlame_read();
void sensorFlame_on();
void sensorFlame_off();

#endif 

//Den är delen är vara hur de stänge sig och hur de kommer att aktivera sig