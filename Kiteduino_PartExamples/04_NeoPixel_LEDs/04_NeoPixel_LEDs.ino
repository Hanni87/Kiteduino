/*
  Kiteduino example 04 – WS2812B LEDs ("NeoPixels")
  =================================================

  What you learn:
    - controlling 15 RGB LEDs with only ONE data pin
    - mixing colours from red, green and blue (0..255 each)
    - setting single LEDs vs. all LEDs
    - fading brightness

  Hardware on the Kiteduino board:
    15x WS2812B, data -> GPIO3 (through a 330 Ohm resistor)

  Library (Library Manager): Adafruit NeoPixel

  Note: 15 LEDs at full white can draw ~0.9 A. Over a weak USB port keep
  the brightness low (see BRIGHTNESS below).
*/

#include <Adafruit_NeoPixel.h>

#define PIN_LEDS    3
#define NUM_LEDS    15
#define BRIGHTNESS  60     // 0..255, global limit for this example

Adafruit_NeoPixel strip(NUM_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();                   // prepare the data pin
  strip.setBrightness(BRIGHTNESS);
  strip.clear();                   // all LEDs off (in memory)
  strip.show();                    // send the data to the LEDs
}

void loop() {
  // 1) All LEDs one colour: red, green, blue
  strip.fill(strip.Color(255, 0, 0));   strip.show();  delay(1000);
  strip.fill(strip.Color(0, 255, 0));   strip.show();  delay(1000);
  strip.fill(strip.Color(0, 0, 255));   strip.show();  delay(1000);

  // 2) Mixed colours
  strip.fill(strip.Color(255, 120, 0)); strip.show();  delay(1000);  // orange
  strip.fill(strip.Color(255, 0, 255)); strip.show();  delay(1000);  // magenta

  // 3) Single LEDs: switch them on one after another
  strip.clear();
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(0, 150, 255));  // LED number i (0..14)
    strip.show();
    delay(100);
  }
  delay(500);

  // 4) A "running light": only one LED on at a time
  for (int round = 0; round < 3; round++) {
    for (int i = 0; i < NUM_LEDS; i++) {
      strip.clear();
      strip.setPixelColor(i, strip.Color(255, 255, 255));
      strip.show();
      delay(50);
    }
  }

  // 5) Fade warm white up and down by scaling the colour values
  for (int level = 0; level <= 255; level += 3) {
    strip.fill(strip.Color(255 * level / 255, 190 * level / 255, 110 * level / 255));
    strip.show();
    delay(10);
  }
  for (int level = 255; level >= 0; level -= 3) {
    strip.fill(strip.Color(255 * level / 255, 190 * level / 255, 110 * level / 255));
    strip.show();
    delay(10);
  }

  // 6) Rainbow: every LED gets a different colour from the colour wheel
  for (long hue = 0; hue < 65536; hue += 512) {
    for (int i = 0; i < NUM_LEDS; i++) {
      long pixelHue = hue + (i * 65536L / NUM_LEDS);
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(15);
  }

  strip.clear();
  strip.show();
  delay(1000);
}
