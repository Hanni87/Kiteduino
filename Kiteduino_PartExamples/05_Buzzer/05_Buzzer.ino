/*
  Kiteduino example 05 – Buzzer
  =============================

  What you learn:
    - switching a load (the buzzer) with a MOSFET transistor
    - making a tone with PWM (a fast on/off square wave)
    - playing a beep pattern and a small melody

  Hardware on the Kiteduino board:
    GPIO4 -> MOSFET Q1 gate. The MOSFET switches the 5 V buzzer to GND.
    GPIO4 HIGH = buzzer powered, LOW = silent.

  Two kinds of buzzers:
    - ACTIVE buzzer : has its own oscillator, beeps when you just apply power
                      -> digitalWrite(HIGH) is enough        (set USE_TONE false)
    - PASSIVE buzzer: is just a little speaker, needs a square wave
                      -> tone(pin, frequency)                (set USE_TONE true)
  Not sure which one you have? Try both!
*/

#define PIN_BUZZER  4
#define USE_TONE    true    // true = passive buzzer (PWM tone), false = active buzzer (DC)
#define BEEP_FREQ   2700    // Hz, most small buzzers are loudest around 2.7 kHz

void buzzerOn(int freq) {
  if (USE_TONE) tone(PIN_BUZZER, freq);
  else          digitalWrite(PIN_BUZZER, HIGH);
}

void buzzerOff() {
  if (USE_TONE) noTone(PIN_BUZZER);
  pinMode(PIN_BUZZER, OUTPUT);       // tone() took over the pin, give it back
  digitalWrite(PIN_BUZZER, LOW);
}

void beep(int ms) {
  buzzerOn(BEEP_FREQ);
  delay(ms);
  buzzerOff();
}

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);   // make sure it is silent at start

  // 1) one long beep
  beep(500);
  delay(1000);

  // 2) the alarm-clock pattern: beep-beep-beep ... pause (3 times)
  for (int i = 0; i < 3; i++) {
    for (int b = 0; b < 3; b++) {
      beep(120);
      delay(120);
    }
    delay(700);
  }
  delay(1000);

  // 3) a frequency sweep (passive buzzer only): hear how the pitch changes
  if (USE_TONE) {
    for (int f = 500; f <= 4000; f += 50) {
      tone(PIN_BUZZER, f);
      delay(15);
    }
    buzzerOff();
    delay(1000);

    // 4) a short melody: C D E F G
    int notes[] = {523, 587, 659, 698, 784};
    for (int i = 0; i < 5; i++) {
      tone(PIN_BUZZER, notes[i]);
      delay(250);
      noTone(PIN_BUZZER);
      delay(50);
    }
    buzzerOff();
  }
}

void loop() {
  // nothing – press RESET to hear it again
}
