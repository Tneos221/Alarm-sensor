#include <Adafruit_NeoPixel.h>
#include "neopixel.h"
#include "flamesensor.h"
#include "gasensor.h"
#include "Adafruit_SGP30.h"

// PINS
#define PIN_BUTTON 3
#define PIN_NEOPIXEL 11
#define NUM_LEDS 24
#define PIN_BUZZER 8

#define PIN_LED_FLAME 6
#define PIN_LED_GAS 7

//  VARIABLES
int stateMode = 0;
bool lastButton = HIGH;
unsigned long lastDebounce = 0;

Adafruit_NeoPixel ring(NUM_LEDS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

void setup() {
  pinMode(PIN_BUTTON, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  pinMode(PIN_LED_FLAME, OUTPUT);
  pinMode(PIN_LED_GAS, OUTPUT);

  digitalWrite(PIN_LED_FLAME, LOW);
  digitalWrite(PIN_LED_GAS, LOW);

  ring.begin();
  ring.show();

  sensorFlame_init();
  sensorGas_init();

  Serial.begin(115200);
  Wire.begin();

}
//Den här delen kommer att controllera dena pin led så man kan see att när dem är på kommer vi ses vilken komponent är på



void loop() {

// BUTTON 
static bool lastButtonState = HIGH;
bool buttonState = digitalRead(PIN_BUTTON);

if (lastButtonState == HIGH && buttonState == LOW) {
  stateMode++;
  if (stateMode > 3) stateMode = 0;
}

lastButtonState = buttonState;
  applyState();
// Den här delen är till knaparna so de ändrar cases och de finns en debouncer för att försoka solva en problem i min projetk 


  //  SENSOR READINGS
uint16_t eco2 = 0;
uint16_t tvoc = 0;

  bool flameDetected = sensorFlame_read();
  bool gasDetected = sensorGas_read( eco2, tvoc);

  //  LED INDICATORS
  if (flameDetected) digitalWrite(PIN_LED_FLAME, HIGH);
  if (gasDetected) digitalWrite(PIN_LED_GAS, HIGH);

  //  NEOPIXEL OUTPUT
  updateNeoPixel(ring, stateMode, flameDetected, gasDetected);

  //  BUZZER
  if (flameDetected || gasDetected) {
    tone(PIN_BUZZER, 1000);
  } else {
    noTone(PIN_BUZZER);
  }

 Serial.print("Button pressed: ");
 Serial.println(buttonState == LOW);
  Serial.print("  ");
  Serial.println(stateMode);
}
// Den här delen kommer att visa i en serial print när man skulle trycka den knap som de finns vilken case de är på.

void applyState() {
  switch (stateMode) {

    case 0:  // Everything OFF
      sensorFlame_off();
      sensorGas_off();
      digitalWrite(PIN_LED_FLAME, LOW);
      digitalWrite(PIN_LED_GAS, LOW);
      turnOffNeoPixel(ring);
      break;

    case 1:  // Flame sensor ON
      sensorFlame_on();
      sensorGas_off();
      digitalWrite(PIN_LED_FLAME, HIGH);
      digitalWrite(PIN_LED_GAS, LOW);
      setNeoSolidColor(ring, 255, 0, 0);
      break;

    case 2:  // Gas sensor ON
      sensorFlame_off();
      sensorGas_on();
      digitalWrite(PIN_LED_FLAME, LOW);
      digitalWrite(PIN_LED_GAS, HIGH);
      setNeoSolidColor(ring, 255, 140, 0);
      break;

    case 3:  // Both ON
      sensorFlame_on();
      sensorGas_on();
      digitalWrite(PIN_LED_FLAME, HIGH);
      digitalWrite(PIN_LED_GAS, HIGH);
      setNeoSolidColor(ring, 255, 255, 0);
      break;
  }
}

//Delen i case säger vad kommer att fungera i vilken case de finns till exempel case 0 allt är stängdt
