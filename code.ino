#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <LiquidCrystal_I2C.h>

#define REPORTING_PERIOD_MS 1000

LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 is the most common I2C address

PulseOximeter pox;
uint32_t tsLastReport = 0;

void onBeatDetected() {
  // Optional: Indicate a heartbeat detected
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Initializing...");
  Serial.begin(115200);

  if (!pox.begin()) {
    lcd.clear();
    lcd.print("Sensor FAILED");
    Serial.println("FAILED");
    for(;;);
  } else {
    lcd.clear();
    lcd.print("Sensor READY");
    Serial.println("SUCCESS");
  }

  pox.setOnBeatDetectedCallback(onBeatDetected);
  delay(2000);
  lcd.clear();
}

void loop() {
  pox.update();

  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("HR:");
    lcd.print(pox.getHeartRate());
    lcd.print(" bpm");

    lcd.setCursor(0, 1);
    lcd.print("SpO2:");
    lcd.print(pox.getSpO2());
    lcd.print(" %");

    Serial.print("Heart rate:");
    Serial.print(pox.getHeartRate());
    Serial.print("bpm / SpO2:");
    Serial.print(pox.getSpO2());
    Serial.println("%");

    tsLastReport = millis();
  }
}
