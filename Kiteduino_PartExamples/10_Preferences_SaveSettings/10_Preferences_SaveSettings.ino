/*
  Kiteduino example 10 – Saving settings permanently (Preferences / NVS)
  ======================================================================

  What you learn:
    - normal variables are lost when the power goes off
    - the ESP32 can store values in its flash memory ("NVS")
    - the Preferences library: a "namespace" with key -> value pairs

  The firmware stores the wake-up time, alarm on/off and buzzer settings
  this way, so they survive a power cut.

  Hardware: only the ESP32 and the two buttons
    Button 1 -> GPIO1 : wake-up hour + 1   (and save)
    Button 2 -> GPIO5 : alarm ON/OFF       (and save)

  Try it: change values, then press RESET or unplug the board.
  The values are still there!  Open the Serial Monitor (115200 baud).
*/

#include <Preferences.h>

#define PIN_BTN1  1
#define PIN_BTN2  5

Preferences prefs;

uint8_t  wakeHour;
bool     alarmOn;
uint32_t bootCount;

void loadSettings() {
  prefs.begin("example", true);              // namespace "example", true = read only
  wakeHour  = prefs.getUChar("wakeH", 7);    // 7 = default if nothing is stored yet
  alarmOn   = prefs.getBool("alarmOn", false);
  bootCount = prefs.getUInt("boots", 0);
  prefs.end();
}

void saveSettings() {
  prefs.begin("example", false);             // false = read / write
  prefs.putUChar("wakeH", wakeHour);
  prefs.putBool("alarmOn", alarmOn);
  prefs.putUInt("boots", bootCount);
  prefs.end();
}

void printSettings() {
  Serial.printf("Wake-up hour: %02u:00   Alarm: %s   Boots: %lu\n",
                wakeHour, alarmOn ? "ON" : "OFF", (unsigned long)bootCount);
}

// very simple press detection (see example 01 for a proper debounce)
bool pressed(uint8_t pin, bool &wasDown) {
  bool down = digitalRead(pin) == LOW;
  bool edge = down && !wasDown;
  wasDown = down;
  return edge;
}
bool down1 = false, down2 = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(PIN_BTN1, INPUT);
  pinMode(PIN_BTN2, INPUT);

  loadSettings();
  bootCount++;           // count how often the board was started
  saveSettings();

  Serial.println("Loaded from flash:");
  printSettings();
}

void loop() {
  if (pressed(PIN_BTN1, down1)) {
    wakeHour = (wakeHour + 1) % 24;
    saveSettings();
    printSettings();
  }
  if (pressed(PIN_BTN2, down2)) {
    alarmOn = !alarmOn;
    saveSettings();
    printSettings();
  }
  delay(30);   // crude debounce
}

/*
  Note: flash memory wears out after ~100 000 writes per cell.
  So save only when a value really changes – never in every loop()!
*/
