/*
  Kiteduino example 01 – Buttons
  ==============================

  What you learn:
    - reading a digital input with digitalRead()
    - "active LOW" buttons with a pull-up resistor
    - detecting the moment a button is PRESSED (edge), not just "is it held"
    - simple debouncing with millis()

  Hardware on the Kiteduino board:
    Button 1 (SW2 "UP")   -> GPIO1
    Button 2 (SW1 "DOWN") -> GPIO5
    Both buttons connect the pin to GND when pressed. An external pull-up
    resistor keeps the pin HIGH when the button is released.

        3.3V
         |
        [R] pull-up
         |
  GPIO --+------ button ------ GND

    released -> HIGH,  pressed -> LOW   ("active LOW")

  Open the Serial Monitor (115200 baud) and press the buttons.
*/

#define PIN_BTN1  1
#define PIN_BTN2  5

#define DEBOUNCE_MS  25   // a mechanical contact "bounces" for a few ms

// Remembered state of each button
bool     lastRaw1 = false, stable1 = false;
uint32_t changed1 = 0;
bool     lastRaw2 = false, stable2 = false;
uint32_t changed2 = 0;
int      pressCount = 0;

// Returns true exactly once per press.
// raw / stable / changed are passed by reference (&) so the function can update them.
bool wasPressed(uint8_t pin, bool &lastRaw, bool &stable, uint32_t &changed) {
  bool raw = (digitalRead(pin) == LOW);    // LOW = pressed

  if (raw != lastRaw) {                    // the pin just changed (maybe bouncing)
    lastRaw = raw;
    changed = millis();                    // restart the "quiet time" timer
  }

  // the pin has been quiet for DEBOUNCE_MS and differs from the accepted state
  if (millis() - changed > DEBOUNCE_MS && raw != stable) {
    stable = raw;
    return raw;                            // true only on the press, not on release
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);                             // give the USB serial port time to connect

  // INPUT (not INPUT_PULLUP) because the board already has external pull-ups
  pinMode(PIN_BTN1, INPUT);
  pinMode(PIN_BTN2, INPUT);

  Serial.println("Press Button 1 or Button 2");
}

void loop() {
  if (wasPressed(PIN_BTN1, lastRaw1, stable1, changed1)) {
    pressCount++;
    Serial.print("Button 1 pressed  -> count = ");
    Serial.println(pressCount);
  }

  if (wasPressed(PIN_BTN2, lastRaw2, stable2, changed2)) {
    pressCount--;
    Serial.print("Button 2 pressed  -> count = ");
    Serial.println(pressCount);
  }

  // Try it: replace the code above with this line and watch what happens
  // when you hold a button – it prints all the time, not once per press:
  // Serial.println(digitalRead(PIN_BTN1));
}
