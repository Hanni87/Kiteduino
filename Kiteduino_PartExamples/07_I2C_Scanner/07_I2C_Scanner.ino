/*
  Kiteduino example 07 – I2C scanner
  ==================================

  What you learn:
    - I2C is a bus: many chips share the same two wires (SDA + SCL)
    - every chip has its own address
    - how to check which chips answer

  Hardware on the Kiteduino board:
    SDA -> GPIO6, SCL -> GPIO7
    Expected devices:
      0x32  RX8130CE real-time clock
      0x3C  SSD1306 OLED display

  Open the Serial Monitor (115200 baud). Great first test for a new board!
*/

#include <Wire.h>

#define PIN_SDA  6
#define PIN_SCL  7

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(PIN_SDA, PIN_SCL);
}

void loop() {
  Serial.println("Scanning I2C bus ...");
  int found = 0;

  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);           // "Hello, is anybody at this address?"
    if (Wire.endTransmission() == 0) {      // 0 = the chip answered (ACK)
      Serial.print("  found device at 0x");
      if (addr < 16) Serial.print("0");
      Serial.print(addr, HEX);
      if (addr == 0x32) Serial.print("  (RX8130CE real-time clock)");
      if (addr == 0x3C) Serial.print("  (SSD1306 OLED)");
      Serial.println();
      found++;
    }
  }

  if (found == 0) Serial.println("  no devices found – check wiring and power");
  Serial.println();
  delay(5000);
}
