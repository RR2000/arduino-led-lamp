# arduino-led-lamp

A small desk lamp made in 2021: an Arduino drives 8 WS2812 ("NeoPixel") LEDs and listens to a cheap
infrared remote. With the remote you can switch the lamp on and off, change brightness and color,
and start a few timed light effects.

Status: **complete**. The code is kept as it was in 2021.

## Hardware

| part | pin |
|---|---|
| WS2812 strip, 8 LEDs, data in | D7 |
| IR receiver (e.g. VS1838B / TSOP38238), signal | D2 |
| 5 V and GND | strip and receiver |

Any AVR board such as an Arduino Uno or Nano works with these pins. With more than a few LEDs at full brightness, power the strip from its own
5 V supply and share GND with the Arduino.

## Building

1. Install the Arduino IDE (or `arduino-cli`).
2. Install the libraries: **FastLED** (3.4 was used) and **IRremote** (3.3 was used; the 3.x API is needed).
3. Open `led-lamp/led-lamp.ino`, select the board and upload.

`led-ir-test/led-ir-test.ino` is the first experiment: one fixed color and the IR codes printed on the serial
monitor (9600 baud). It is handy to read the codes of your own remote.

## Remote codes

The sketch reacts to an NEC remote with address `0xEF00` (the codes `0x00`-`0x17` match the common 24-key remote sold with RGB LED strips).

| command | action |
|---|---|
| `0x00` / `0x01` | brightness up / down |
| `0x02` / `0x03` | off / on |
| `0x04` `0x05` `0x06` `0x07` | red, green, blue, white |
| `0x08` `0x09` `0x0A` `0x0C` `0x0D` `0x0E` | other fixed hues |
| `0x0B` | effect: random color every 0.5 s |
| `0x0F` | effect: red, green, blue, one minute each |
| `0x17` | effect: smooth rainbow |
| `0x16` | stop the effect |
| `0x10` / `0x14` | hue +5 / -5 degrees |

If your remote sends other codes, open the serial monitor, read them and change the `if` chain in `loop()`.

## History

The repository was created in 2026 from the dated copies I still had, so the commits carry the original
dates (June and July 2021). The folders were renamed in English afterwards (`lampada` became `led-lamp`).

## License

My code is released under the MIT License, see [LICENSE](LICENSE).

`led-lamp/PinDefinitionsAndMore.h` is not mine: it comes unchanged from the examples of
[Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote), copyright Armin Joachimsmeyer,
and its header states the GNU GPL v3 or later (text in [LICENSES/GPL-3.0.txt](LICENSES/GPL-3.0.txt)).
