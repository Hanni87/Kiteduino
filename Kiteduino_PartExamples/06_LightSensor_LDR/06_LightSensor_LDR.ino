/*
  Kiteduino example 06 – Light sensor (photoresistor / LDR)
  =========================================================

  What you learn:
    - reading an analog voltage with analogRead()
    - a voltage divider turns a changing resistance into a changing voltage
    - averaging to get a calm value
    - a threshold with hysteresis (so it doesn't flicker at the border)

  Hardware on the Kiteduino board:
    LDR voltage divider -> GPIO0 (ADC)
    More light -> higher value. Range 0..4095 (12 bit), 0..~3.3 V.

         3.3V
          |
        [LDR]   resistance goes DOWN with more light
          |
  GPIO0 --+
          |
         [R]
          |
         GND

  The firmware uses this to dim the OLED in a dark bedroom.
  Open the Serial Monitor or Serial Plotter (115200 baud) and cover the sensor.
*/

#define PIN_LDR       0
#define DARK_LEVEL    300   // below this value we call it "dark"
#define HYSTERESIS    80    // must go above DARK_LEVEL + HYSTERESIS to be "bright" again

bool isDark = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);         // values 0..4095
}

void loop() {
  // average 8 readings to reduce noise
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_LDR);
  int value = sum / 8;

  int milliVolts = analogReadMilliVolts(PIN_LDR);   // ESP32 can also give millivolts

  // threshold with hysteresis
  if (!isDark && value < DARK_LEVEL)              isDark = true;
  if (isDark  && value > DARK_LEVEL + HYSTERESIS) isDark = false;

  Serial.print("raw:");
  Serial.print(value);
  Serial.print("  mV:");
  Serial.print(milliVolts);
  Serial.print("  ");
  Serial.println(isDark ? "DARK" : "bright");

  delay(200);
}
