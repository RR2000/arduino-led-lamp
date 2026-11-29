#include <FastLED.h>
#include <IRremote.h>

#define LED_PIN     7
#define NUM_LEDS    8
#define IR_RECEIVE_PIN    2

CRGB leds[NUM_LEDS];     

void showColor(int, int, int);

void setup() {
  Serial.begin(9600);     
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK, USE_DEFAULT_FEEDBACK_LED_PIN); 
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
}

void loop() {
  showColor(204,45,0);
  if (IrReceiver.decode()) {

        // Print a short summary of received data
        IrReceiver.printIRResultShort(&Serial);
        if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
            // We have an unknown protocol here, print more info
            IrReceiver.printIRResultRawFormatted(&Serial, true);
        }
        Serial.println();

        IrReceiver.resume(); // Enable receiving of the next value

        if (IrReceiver.decodedIRData.command == 0x10) {
            // do something
        } else if (IrReceiver.decodedIRData.command == 0x11) {
            // do something else
        }
    }
}

void showColor(int R, int G, int B){
  leds[0] = CRGB(R, G, B);
  leds[1] = CRGB(R, G, B);
  leds[2] = CRGB(R, G, B);
  leds[3] = CRGB(R, G, B);
  leds[4] = CRGB(R, G, B);
  leds[5] = CRGB(R, G, B);
  leds[6] = CRGB(R, G, B);
  leds[7] = CRGB(R, G, B);
  FastLED.show();
}
