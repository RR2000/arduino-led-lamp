#include <Arduino.h>

#include <FastLED.h>

#include "PinDefinitionsAndMore.h"

#include <IRremote.h>

#define LED_PIN 7
#define IR_RECEIVE_PIN 2
#define NUM_LEDS 8
void turnOff();
void turnOn();
int brightness = 20;
void brightUp();
void brightDown();

int firstTime = 1;
int period = 200;
int periodF = 200;
unsigned long time_now = 0;
unsigned long time_now_function = 0;

int pFunction = 0;
int

function = 0;

CRGB leds[NUM_LEDS];
int pH = 000;
int pS = 000;
int pV = 100;
void setup() {
  Serial.begin(9600);
  // Just to know which program is running on my Arduino
  Serial.println(F("START "
    __FILE__ " from "
    __DATE__ "\r\nUsing library version "
    VERSION_IRREMOTE));

  /*
   * Start the receiver, enable feedback LED and take LED feedback pin from the internal boards definition
   */
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK, USE_DEFAULT_FEEDBACK_LED_PIN);

  FastLED.addLeds < WS2812, LED_PIN, GRB > (leds, NUM_LEDS);

  Serial.print(F("Ready to receive IR signals at pin "));
  Serial.println(IR_RECEIVE_PIN);

  turnOff();
}

int isTurnedOn = 0;

int num = 0;
void loop() {

  if (millis() >= time_now + period) {
    time_now += period;
    if (IrReceiver.decode()) {

      // Print a short summary of received data
      IrReceiver.printIRResultShort( & Serial);

      /*
       * Finally, check the received data and perform actions according to the received command
       */
      Serial.println(IrReceiver.decodedIRData.address == 0xEF00);
      Serial.println(IrReceiver.decodedIRData.address);
      Serial.println(0xEF00);
      if (IrReceiver.decodedIRData.address == 0xEF00) {
        if (IrReceiver.decodedIRData.command == 0x00) {
          brightUp();
        } else if (IrReceiver.decodedIRData.command == 0x01) {
          brightDown();
        } else if (IrReceiver.decodedIRData.command == 0x02) {
          turnOff();
        } else if (IrReceiver.decodedIRData.command == 0x03) {
          turnOn(pH, pS, pV);
        } else if (IrReceiver.decodedIRData.command == 0x04) {
          function = 0;
          pFunction = 0;
          turnOn(000, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x05) {
          function = 0;
          pFunction = 0;
          turnOn(120, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x06) {
          function = 0;
          pFunction = 0;
          turnOn(240, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x07) {
          function = 0;
          pFunction = 0;
          turnOn(000, 000, 100);
        } else if (IrReceiver.decodedIRData.command == 0x08) {
          function = 0;
          pFunction = 0;
          turnOn(040, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x09) {
          function = 0;
          pFunction = 0;
          turnOn(160, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x0A) {
          function = 0;
          pFunction = 0;
          turnOn(280, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x0B) {
          function = 1;
        } else if (IrReceiver.decodedIRData.command == 0x0C) {
          function = 0;
          pFunction = 0;
          turnOn(80, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x0D) {
          function = 0;
          pFunction = 0;
          turnOn(200, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x0E) {
          function = 0;
          pFunction = 0;
          turnOn(320, 100, 100);
        } else if (IrReceiver.decodedIRData.command == 0x0F) {
          function = 2;
        } else if (IrReceiver.decodedIRData.command == 0x10) {
          turnOn((pH + 5) % 360, pS, pV);
        } else if (IrReceiver.decodedIRData.command == 0x11) {

        } else if (IrReceiver.decodedIRData.command == 0x12) {

        } else if (IrReceiver.decodedIRData.command == 0x13) {

        } else if (IrReceiver.decodedIRData.command == 0x14) {
          turnOn((pH - 5) % 360, pS, pV);
        } else if (IrReceiver.decodedIRData.command == 0x15) {

        } else if (IrReceiver.decodedIRData.command == 0x16) {
          function = 0;
        } else if (IrReceiver.decodedIRData.command == 0x17) {
          function = 4;
        }
      }
    }
    IrReceiver.resume(); // Enable receiving of the next value
  }

  if (millis() >= time_now_function + periodF) {
    time_now_function += periodF;

    if (function == 1) {
      periodF = 500;
      pS = 100;
      turnOn(random(5, 361), pS, pV);
    }

    if (function == 2) {
      periodF = 10000;
      pS = 100;
      if (num == 0)
        turnOn(0, pS, pV);
      else if (num == 1)
        turnOn(120, pS, pV);
      else if (num == 2)
        turnOn(240, pS, pV);
      num = num + 1;
      num = num % 3;
    }

    if (function == 4) {
      periodF = 200;
      pS = 100;
      turnOn((pH + 5) % 360, pS, pV);
    }
  }

}

void showHSV(int H, int S, int V, int ignore) {
  if (ignore == 0) {
    pH = H;
    pS = S;
    pV = V;
  }

  H = (H / 360.0) * 255;
  S = (S / 100.0) * 255;
  V = (V / 100.0) * 255;

  Serial.println(H);
  Serial.println(S);
  Serial.println(V);
  Serial.println(brightness);

  int rBright = V * brightness / 100.0;
  Serial.println(rBright);

  leds[0] = CHSV(H, S, rBright);
  leds[1] = CHSV(H, S, rBright);
  leds[2] = CHSV(H, S, rBright);
  leds[3] = CHSV(H, S, rBright);
  leds[4] = CHSV(H, S, rBright);
  leds[5] = CHSV(H, S, rBright);
  leds[6] = CHSV(H, S, rBright);
  leds[7] = CHSV(H, S, rBright);
  FastLED.show();
}

int pBr;
int first = 1;

void turnOn(int H, int S, int V) {
  if (isTurnedOn == 0) {
    if (first == 1) {
      brightness = 40;
      first = 0;
    } else {
      brightness = pBr;

      function = pFunction;
    }
    isTurnedOn = 1;
  }
  showHSV(H, S, V, 0);
}

void turnOff() {
  if (isTurnedOn == 1) {
    pBr = brightness;
    brightness = 0;
    showHSV(pH, pS, pV, 0);
    isTurnedOn = 0;
    pFunction = function;

    function = 0;
  }
}

void brightUp() {
  if (brightness + 10 > 100) {
    brightness = 100;
  } else {
    brightness += 10;
  }
  turnOn(pH, pS, pV);
}
void brightDown() {
  if (brightness - 10 < 10) {
    brightness = 10;
  } else {
    brightness -= 10;
  }
  turnOn(pH, pS, pV);
}