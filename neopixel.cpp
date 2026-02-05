#include "neopixel.h"

void turnOffNeoPixel(Adafruit_NeoPixel &strip) {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, 0);
  }
  strip.show();
}

void setNeoSolidColor(Adafruit_NeoPixel &strip, uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void updateNeoPixel(Adafruit_NeoPixel &strip, int stateMode, bool flame, bool gas) {


  if (!flame && !gas) return;

  int half = strip.numPixels() / 2;
  if (flame) {
    for (int i = 0; i < half; i++) {
      strip.setPixelColor(i, strip.Color(255, 0, 0));
    }
  }
  if (gas) {
    for (int i = half; i < strip.numPixels(); i++) {
      strip.setPixelColor(i, strip.Color(255, 140, 0));
    }
  }
//Den här delel kontrollerear neopixel och hur kommer de att visa i med gas och flame sensor är på och de är halv flame halv gas
  strip.show();
}
