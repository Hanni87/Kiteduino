/*
  Kiteduino example 02 – Rotary encoder
  =====================================

  What you learn:
    - how a rotary encoder signals direction with two pins (A and B)
    - "quadrature" signals and a lookup table to decode them
    - using interrupts so no step is missed

  Hardware on the Kiteduino board:
    Encoder A -> GPIO20
    Encoder B -> GPIO21
    Common pin -> GND, external pull-ups on A and B

  How it works:
    Turning the knob switches A and B on and off, one slightly after the other:

      clockwise:          A  ‾‾|__|‾‾|__        counter-clockwise:   A  ‾|__|‾‾|__|‾
                          B  ‾|__|‾‾|__|‾                            B  ‾‾|__|‾‾|__

    Whoever changes first tells us the direction. Each change of A or B is one
    "step"; one click (detent) of the knob is 4 steps on this encoder.

    We store the old state (2 bits) and the new state (2 bits). Together they
    form a number 0..15, and the table says: +1, -1 or 0 (no / invalid move).

  Open the Serial Monitor (115200 baud) and turn the knob.
*/

#define PIN_ENC_A  20
#define PIN_ENC_B  21

#define STEPS_PER_DETENT  4

// index = (oldA oldB newA newB) as a 4-bit number
const int8_t ENC_TABLE[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

// "volatile": changed inside the interrupt, so the compiler must always re-read it
volatile int32_t encSteps = 0;
volatile uint8_t encPrev  = 0;

// Interrupt Service Routine: runs automatically every time A or B changes.
// Keep it short! IRAM_ATTR puts it in fast RAM (required on the ESP32).
void IRAM_ATTR encoderISR() {
  uint8_t now = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  encSteps += ENC_TABLE[(encPrev << 2) | now];
  encPrev = now;
}

int position = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(PIN_ENC_A, INPUT);   // external pull-ups on the board
  pinMode(PIN_ENC_B, INPUT);

  encPrev = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), encoderISR, CHANGE);

  Serial.println("Turn the encoder");
}

void loop() {
  // take a safe copy of the counter (interrupts off for a moment)
  noInterrupts();
  int32_t steps = encSteps;
  int32_t clicks = steps / STEPS_PER_DETENT;
  encSteps -= clicks * STEPS_PER_DETENT;   // keep the "half click" rest
  interrupts();

  if (clicks != 0) {
    position += clicks;
    Serial.print(clicks > 0 ? "clockwise         " : "counter-clockwise ");
    Serial.print("position = ");
    Serial.println(position);
  }
}
