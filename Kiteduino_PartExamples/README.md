# Kiteduino – part examples

Small sketches, one per part of the Kiteduino v3 light alarm. Each one uses the
same pins as the full firmware (`Kiteduino_fullExample`), so you can run them on
the finished board without changing any wiring.

**Board settings:** "ESP32C3 Dev Module" (esp32 core 3.x), *USB CDC On Boot: Enabled*
**Libraries:** Adafruit SSD1306, Adafruit GFX, Adafruit BusIO, Adafruit NeoPixel
**Serial Monitor:** 115200 baud

## Pin overview

| GPIO    | Function                | Note                         |
|---------|-------------------------|------------------------------|
| 3       | LEDs (15 × WS2812B)     | One chain, data in at LED 1  |
| 4       | Buzzer                  | PWM via the MOSFET           |
| 6 / 7   | I²C SDA / SCL           | OLED 0x3C, RTC 0x32          |
| 1 / 5   | Button UP / DOWN        | Pressed = LOW                |
| 20 / 21 | Rotary encoder A / B    | Pull-ups on the board        |
| 0       | Light sensor            | analogRead, 0–4095           |
| 10 / 9  | RTC alarm / BOOT button | GPIO9 is free after boot     |

## Sketches

| #  | Sketch                        | Part                          | Pins            | New idea                                      |
|----|-------------------------------|-------------------------------|-----------------|-----------------------------------------------|
| 01 | `01_Buttons`                  | 2 push buttons                | GPIO1, GPIO5    | digitalRead, active LOW, debouncing, edges    |
| 02 | `02_RotaryEncoder`            | Rotary encoder                | GPIO20, GPIO21  | quadrature signals, interrupts, lookup table  |
| 03 | `03_OLED_Display`             | SSD1306 OLED 128x64           | SDA 6 / SCL 7   | I2C, text, shapes, `display()`                |
| 04 | `04_NeoPixel_LEDs`            | 15x WS2812B                   | GPIO3           | RGB colours, single / all LEDs, fading        |
| 05 | `05_Buzzer`                   | Buzzer via MOSFET             | GPIO4           | transistor switch, PWM tone, active/passive   |
| 06 | `06_LightSensor_LDR`          | Photoresistor                 | GPIO0 (ADC)     | analogRead, voltage divider, hysteresis       |
| 07 | `07_I2C_Scanner`              | I2C bus (RTC + OLED)          | SDA 6 / SCL 7   | bus addresses (0x32 RTC, 0x3C OLED)           |
| 08 | `08_RTC_Clock`                | RX8130CE real-time clock      | I2C 0x32        | registers, BCD, set time via Serial           |
| 09 | `09_RTC_Alarm_Interrupt`      | RX8130CE alarm + /IRQ         | GPIO10          | hardware alarm, interrupt + flag              |
| 10 | `10_Preferences_SaveSettings` | ESP32 flash (NVS)             | –               | settings survive power-off                    |

## Suggested order for the presentation

1. **Inputs:** 01 Buttons → 02 Encoder → 06 Light sensor
2. **Outputs:** 04 LEDs → 05 Buzzer → 03 OLED
3. **Time:** 07 I2C scanner → 08 RTC clock → 09 RTC alarm
4. **Memory:** 10 Preferences
5. Then the full firmware: it is exactly these building blocks combined.

## Where to find each part in the full firmware

| Example | Functions in `Kiteduino_fullExample.ino`                        |
|---------|------------------------------------------------------------------|
| 01      | `buttonPressed()`                                                |
| 02      | `encoderISR()`, `readEncoder()`                                  |
| 03      | `drawClock()`, `drawList()`, `printCentered()`                   |
| 04      | `ledsOff()`, `applyTestLeds()`                                   |
| 05      | `setBuzzer()`                                                    |
| 06      | `updateOledBrightness()`, `sampleLdr()`                          |
| 08      | `rtcRead()`, `rtcWrite()`, `rtcGetTime()`, `rtcSetTime()`        |
| 09      | `rtcSetAlarm()`, `rtcISR()`, `checkRtcAlarm()`                   |
| 10      | `loadSettings()`, `saveSettings()`                               |
