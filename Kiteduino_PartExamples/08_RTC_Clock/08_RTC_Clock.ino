/*
  Kiteduino example 08 – Real-time clock RX8130CE: read and set the time
  ======================================================================

  What you learn:
    - talking to a chip by reading and writing its REGISTERS over I2C
    - BCD numbers (how clock chips store digits)
    - why a real-time clock keeps the time even when the board is unplugged
      (backup battery)

  Hardware on the Kiteduino board:
    RX8130CE at I2C address 0x32, SDA GPIO6, SCL GPIO7

  Registers we use (from the RX8130CE datasheet):
    0x10 SEC   0x11 MIN   0x12 HOUR   0x13 WEEK   0x14 DAY   0x15 MONTH   0x16 YEAR
    0x1D FLAG  (bit 1 "VLF" = the clock lost power, time is invalid)
    0x1E CTRL0 (bit 6 "STOP" = pause the clock while we write the time)

  BCD (binary coded decimal): each hex digit holds one decimal digit.
    Time 47 seconds  -> stored as 0x47  (= 0100 0111)
    To convert: tens = upper 4 bits, ones = lower 4 bits.

  Usage: open the Serial Monitor (115200 baud, line ending "Newline").
    The time is printed every second.
    To set the time, type for example:   14:30:00 09.12.26
*/

#include <Wire.h>

#define PIN_SDA   6
#define PIN_SCL   7
#define RTC_ADDR  0x32

#define REG_SEC    0x10
#define REG_FLAG   0x1D
#define REG_CTRL0  0x1E
#define FLAG_VLF   0x02
#define CTRL0_STOP 0x40

// ---------- BCD helpers ----------
uint8_t bcdToDec(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }
uint8_t decToBcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }

// ---------- low level register access ----------
// Read n registers starting at 'reg'
void rtcRead(uint8_t reg, uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);                    // tell the chip where we want to start reading
  Wire.endTransmission(false);        // false = keep the bus (repeated start)
  Wire.requestFrom((uint8_t)RTC_ADDR, n);
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
}

// Write n registers starting at 'reg'
void rtcWrite(uint8_t reg, const uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  Wire.write(buf, n);
  Wire.endTransmission();
}

uint8_t rtcReadReg(uint8_t reg)            { uint8_t v; rtcRead(reg, &v, 1); return v; }
void    rtcWriteReg(uint8_t reg, uint8_t v) { rtcWrite(reg, &v, 1); }

// ---------- time ----------
int hour, minute, second, day, month, year;

void readTime() {
  uint8_t r[7];
  rtcRead(REG_SEC, r, 7);             // read all 7 time registers in one go
  second = bcdToDec(r[0] & 0x7F);     // masks remove unused bits
  minute = bcdToDec(r[1] & 0x7F);
  hour   = bcdToDec(r[2] & 0x3F);
  day    = bcdToDec(r[4] & 0x3F);     // r[3] is the weekday, skipped here
  month  = bcdToDec(r[5] & 0x1F);
  year   = 2000 + bcdToDec(r[6]);
}

void setTime(int hh, int mm, int ss, int dd, int mo, int yy) {
  uint8_t ctrl0 = rtcReadReg(REG_CTRL0);
  rtcWriteReg(REG_CTRL0, ctrl0 | CTRL0_STOP);        // pause the clock

  uint8_t r[7] = {decToBcd(ss), decToBcd(mm), decToBcd(hh),
                  0x01,                              // weekday (one bit per day), not used here
                  decToBcd(dd), decToBcd(mo), decToBcd(yy % 100)};
  rtcWrite(REG_SEC, r, 7);

  rtcWriteReg(REG_CTRL0, ctrl0 & ~CTRL0_STOP);       // run again
  rtcWriteReg(REG_FLAG, 0x00);                       // clear VLF: time is valid now
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(PIN_SDA, PIN_SCL);

  Wire.beginTransmission(RTC_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println("RTC not found!");
    while (true) delay(100);
  }

  if (rtcReadReg(REG_FLAG) & FLAG_VLF) {
    Serial.println("The RTC lost power – the time is not valid. Please set it.");
  }
  Serial.println("Type  hh:mm:ss dd.mm.yy  to set the time");
}

void loop() {
  // ---- set the time from the Serial Monitor ----
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    int hh, mm, ss, dd, mo, yy;
    if (sscanf(line.c_str(), "%d:%d:%d %d.%d.%d", &hh, &mm, &ss, &dd, &mo, &yy) == 6) {
      setTime(hh, mm, ss, dd, mo, yy);
      Serial.println("Time set!");
    } else {
      Serial.println("Format: 14:30:00 09.12.26");
    }
  }

  // ---- print the time once per second ----
  static int lastSecond = -1;
  readTime();
  if (second != lastSecond) {
    lastSecond = second;
    char buf[32];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d  %02d.%02d.%04d",
             hour, minute, second, day, month, year);
    Serial.println(buf);
  }
  delay(50);
}
