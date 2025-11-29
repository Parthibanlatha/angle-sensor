#include <Arduino.h>
#include <TinyMPU6050.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LiquidCrystal_I2C.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// MPU6050 setup
MPU6050 mpu(Wire);

// --- Filter variables ---
float zAngleFiltered = 0.0;
const float alpha = 0.9;   // smoothing factor

// --- Reset offset ---
float zOffset = 0.0;

// --- Button pin ---
const int buttonPin = 2;

void setup() {
  Serial.begin(115200);

  // Initialize MPU6050
  mpu.Initialize();
  mpu.Calibrate();

  // LCD init
  lcd.init();
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("LOCK ANGLE TEST");

  // Button setup
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.print("GyroZ Offset = ");
  Serial.println(mpu.GetGyroZOffset());

  delay(2000);
  lcd.clear();
}

void loop() {
  // Update MPU6050 calculations
  mpu.Execute();

  // 1) Get raw Z angle
  float zRaw = mpu.GetAngZ();

  // 2) Apply exponential smoothing filter
  zAngleFiltered = alpha * zAngleFiltered + (1.0 - alpha) * zRaw;

  // 3) Check button press → reset offset
  if (digitalRead(buttonPin) == LOW) {
    zOffset = zAngleFiltered;   // store current angle as new zero
    Serial.println("Reset pressed → new zero set");
    delay(300); // debounce
  }

  // 4) Apply offset
  float zRelative = zAngleFiltered - zOffset;

  // 5) Display relative angle on LCD
  lcd.setCursor(0, 0);
  lcd.print("Angle (deg):   "); // clear old chars
  lcd.setCursor(0, 1);
  lcd.print(zRelative, 2);

  // 6) Print to Serial
  Serial.print("Raw Z = ");
  Serial.print(zRaw, 2);
  Serial.print(" | Filtered Z = ");
  Serial.print(zAngleFiltered, 2);
  Serial.print(" | Relative Z = ");
  Serial.println(zRelative, 2);

  delay(500); // update rate
}