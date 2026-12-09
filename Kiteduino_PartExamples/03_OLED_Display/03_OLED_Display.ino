/*
  Kiteduino example 03 – OLED display (SSD1306, 128x64, I2C)
  ==========================================================

  What you learn:
    - starting the I2C bus on custom pins
    - writing text in different sizes
    - drawing lines, rectangles and circles
    - the "draw into memory, then display()" principle

  Hardware on the Kiteduino board:
    SDA -> GPIO6,  SCL -> GPIO7,  I2C address 0x3C

  Libraries (Library Manager): Adafruit SSD1306, Adafruit GFX

  Coordinates: (0,0) is the top-left corner, x goes right (0..127),
  y goes down (0..63). Many of these displays have a yellow top
  strip (rows 0..15) and a blue lower part.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define PIN_SDA  6
#define PIN_SCL  7

Adafruit_SSD1306 display(128, 64, &Wire, -1);   // width, height, I2C bus, no reset pin

void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_SDA, PIN_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Display not found! Check the wiring / address.");
    while (true) delay(100);
  }

  // ---- Page 1: text ----
  display.clearDisplay();                 // clear the memory (not the screen yet!)
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);                 // 6x8 pixels per character
  display.setCursor(0, 0);
  display.println("Hello Kiteduino!");

  display.setTextSize(2);                 // 12x16 pixels per character
  display.setCursor(0, 20);
  display.println("Size 2");

  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Number: ");
  display.print(42);

  display.display();                      // NOW send the memory to the screen
  delay(3000);

  // ---- Page 2: shapes ----
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);         // frame
  display.drawLine(0, 0, 127, 63, SSD1306_WHITE);         // diagonal
  display.fillCircle(32, 32, 12, SSD1306_WHITE);          // filled circle
  display.drawCircle(96, 32, 12, SSD1306_WHITE);          // circle outline
  display.fillRoundRect(52, 44, 24, 12, 3, SSD1306_WHITE);
  display.display();
  delay(3000);
}

// ---- Page 3: a counter that updates (like a clock does) ----
void loop() {
  static int seconds = 0;

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Running for:");

  display.setTextSize(3);
  display.setCursor(10, 25);
  display.print(seconds);
  display.print(" s");

  // a progress bar that fills every 10 seconds
  display.drawRect(0, 56, 128, 8, SSD1306_WHITE);
  display.fillRect(0, 56, (seconds % 10 + 1) * 128 / 10, 8, SSD1306_WHITE);

  display.display();
  seconds++;
  delay(1000);
}
