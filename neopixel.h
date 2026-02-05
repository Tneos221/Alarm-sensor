#ifndef NEOPIXEL_CONTROL_H
#define NEOPIXEL_CONTROL_H

#include <Adafruit_NeoPixel.h>

void turnOffNeoPixel(Adafruit_NeoPixel &strip);
void setNeoSolidColor(Adafruit_NeoPixel &strip, uint8_t r, uint8_t g, uint8_t b);
void updateNeoPixel(Adafruit_NeoPixel &strip, int stateMode, bool flame, bool gas);

#endif
