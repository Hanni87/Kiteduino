/*
  Kiteduino example 09 – RTC alarm with interrupt
  ===============================================

  What you learn:
    - letting the clock chip do the waiting: it compares the time with an
      alarm time and pulls its /IRQ pin LOW when they match
    - reacting to a pin with an interrupt (attachInterrupt) and a flag
    - clearing the alarm flag so the next alarm can fire

  Hardware on the Kiteduino board:
    RX8130CE (I2C 0x32, SDA GPIO6, SCL GPIO7)
    RX8130CE /IRQ -> GPIO10 (10k pull-up: HIGH normally, LOW = alarm)

  Registers (RX8130CE datasheet):
    0x17 ALARM MIN, 0x18 ALARM HOUR, 0x19 ALARM DAY/WEEK
         bit 7 "AE" = 1 means "ignore this register" -> we ignore the day
         so the alarm fires every day at hh:mm
    0x1C EXT   bit 3 WADA = 1: register 0x19 is "day" (we ignore it anyway)
    0x1D FLAG  bit 3 AF   = alarm happened
    0x1E CTRL0 bit 3 AIE  = alarm interrupt enable (drive /IRQ pin)

  This example sets an alarm for the NEXT full minute, so you only wait < 60 s.
  Open the Serial Monitor (115200 baud).
*/

#include <Wire.h>

#define PIN_SDA      6
#define PIN_SCL      7
#define PIN_RTC_INT  10
#define RTC_ADDR     0x32

#define REG_SEC      0x10
#define REG_ALM_MIN  0x17
#define REG_EXT      0x1C
#define REG_FLAG     0x1D
#define REG_CTRL0    0x1E

#define EXT_TE       0x10
#define EXT_WADA     0x08
#define FLAG_AF      0x08
#define CTRL0_AIE    0x08
#define ALM_IGNORE   0x80

uint8_t bcdToDec(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }
uint8_t decToBcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }

void rtcRead(uint8_t reg, uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)RTC_ADDR, n);
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
}
void rtcWrite(uint8_t reg, const uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  Wire.write(buf, n);
  Wire.endTransmission();
}
uint8_t rtcReadReg(uint8_t reg)            { uint8_t v; rtcRead(reg, &v, 1); return v; }
void    rtcWriteReg(uint8_t reg, uint8_t v) { rtcWrite(reg, &v, 1); }

// ---------- the interrupt ----------
// Never do I2C or Serial inside an interrupt! Only set a flag, loop() does the rest.
volatile bool alarmFlag = false;

void IRAM_ATTR rtcISR() {
  alarmFlag = true;
}

// ---------- alarm functions ----------
void clearAlarmFlag() {
  uint8_t f = rtcReadReg(REG_FLAG);
  rtcWriteReg(REG_FLAG, f & ~FLAG_AF);   // writing 0 to AF clears it -> /IRQ goes HIGH
}

void setDailyAlarm(uint8_t hh, uint8_t mm) {
  uint8_t ctrl0 = rtcReadReg(REG_CTRL0);
  rtcWriteReg(REG_CTRL0, ctrl0 & ~CTRL0_AIE);            // alarm off while changing it

  uint8_t ext = rtcReadReg(REG_EXT);
  rtcWriteReg(REG_EXT, (ext & ~EXT_TE) | EXT_WADA);

  uint8_t a[3] = {decToBcd(mm), decToBcd(hh), ALM_IGNORE};  // min, hour, day = ignore
  rtcWrite(REG_ALM_MIN, a, 3);
  clearAlarmFlag();

  rtcWriteReg(REG_CTRL0, ctrl0 | CTRL0_AIE);             // alarm interrupt ON
}

void printTime() {
  uint8_t r[3];
  rtcRead(REG_SEC, r, 3);
  char buf[12];
  snprintf(buf, sizeof(buf), "%02u:%02u:%02u",
           bcdToDec(r[2] & 0x3F), bcdToDec(r[1] & 0x7F), bcdToDec(r[0] & 0x7F));
  Serial.print(buf);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(PIN_SDA, PIN_SCL);
  pinMode(PIN_RTC_INT, INPUT);                   // external pull-up on the board

  // read the current time and set the alarm one minute later
  uint8_t r[3];
  rtcRead(REG_SEC, r, 3);
  uint8_t mm = bcdToDec(r[1] & 0x7F);
  uint8_t hh = bcdToDec(r[2] & 0x3F);
  mm++;
  if (mm == 60) { mm = 0; hh = (hh + 1) % 24; }

  setDailyAlarm(hh, mm);
  attachInterrupt(digitalPinToInterrupt(PIN_RTC_INT), rtcISR, FALLING);  // HIGH -> LOW

  Serial.print("Now: ");
  printTime();
  Serial.printf("   alarm set for %02u:%02u – waiting ...\n", hh, mm);
}

void loop() {
  if (alarmFlag) {
    alarmFlag = false;
    if (rtcReadReg(REG_FLAG) & FLAG_AF) {        // really our alarm?
      Serial.print(">>> ALARM! at ");
      printTime();
      Serial.println("  (it will fire again tomorrow at the same time)");
      clearAlarmFlag();
    }
  }

  // show that loop() is free to do other things while we wait
  static uint32_t last = 0;
  if (millis() - last > 10000) {
    last = millis();
    Serial.print("still waiting, time is ");
    printTime();
    Serial.print("   /IRQ pin = ");
    Serial.println(digitalRead(PIN_RTC_INT) ? "HIGH" : "LOW");
  }
}
