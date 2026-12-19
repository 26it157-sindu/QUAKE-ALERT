/*
  QuakeAlert - Classroom Vibration Alarm Demonstration
  Board: Arduino Uno

  This is a classroom project that detects nearby vibration.
  It is NOT a real earthquake early-warning or life-safety device.

  WIRING
  ---------------------------------------------------
  SW-420 Sensor:
    VCC -> 5V
    GND -> GND
    DO  -> D2

  I2C 16x2 LCD:
    VCC -> 5V
    GND -> GND
    SDA -> A4
    SCL -> A5

  Active Buzzer:
    + -> D8
    - -> GND

  Green LED:
    D9 -> 220 ohm resistor -> LED long leg
    LED short leg -> GND

  Red LED:
    D10 -> 220 ohm resistor -> LED long leg
    LED short leg -> GND
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pins ----------
const byte SW420_PIN = 2;
const byte BUZZER_PIN = 8;
const byte GREEN_LED_PIN = 9;
const byte RED_LED_PIN = 10;

// Change 0x27 to 0x3F if your LCD does not display text.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------- Adjustable settings ----------
const byte VIBRATION_COUNT_FOR_ALERT = 4;
const unsigned long VIBRATION_WINDOW_MS = 1500;
const unsigned long DEBOUNCE_MS = 60;

const unsigned long MIN_ALERT_TIME_MS = 8000;
const unsigned long STABLE_TIME_TO_RESET_MS = 5000;

const unsigned long BUZZER_ON_TIME_MS = 250;
const unsigned long BUZZER_OFF_TIME_MS = 250;

// Change to LOW if your SW-420 gives LOW during vibration.
const int SENSOR_ACTIVE_STATE = HIGH;

// ---------- Variables ----------
bool alertActive = false;
bool previousSensorState = LOW;
bool buzzerState = false;

byte vibrationCount = 0;

unsigned long vibrationWindowStart = 0;
unsigned long lastDetectionTime = 0;
unsigned long alertStartTime = 0;
unsigned long lastBuzzerChangeTime = 0;

// ---------- Functions ----------
void showLCD(const char *line1, const char *line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void buzzerOn() {
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerState = true;
}

void buzzerOff() {
  digitalWrite(BUZZER_PIN, LOW);
  buzzerState = false;
}

void normalMode() {
  alertActive = false;
  vibrationCount = 0;

  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  buzzerOff();

  showLCD("Status: NORMAL", "Monitoring...");

  Serial.println("State: NORMAL");
}

void alertMode() {
  alertActive = true;
  alertStartTime = millis();
  lastBuzzerChangeTime = millis();

  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);

  showLCD("SHAKING DETECTED", "Take Safe Action");

  Serial.println("State: ALERT");
}

void updateBuzzer() {
  unsigned long now = millis();

  if (buzzerState) {
    if (now - lastBuzzerChangeTime >= BUZZER_ON_TIME_MS) {
      buzzerOff();
      lastBuzzerChangeTime = now;
    }
  } else {
    if (now - lastBuzzerChangeTime >= BUZZER_OFF_TIME_MS) {
      buzzerOn();
      lastBuzzerChangeTime = now;
    }
  }
}

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);

  pinMode(SW420_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  buzzerOff();

  lcd.init();
  lcd.backlight();

  showLCD("QuakeAlert", "Starting...");
  delay(2000);

  normalMode();
}

// ---------- Main loop ----------
void loop() {
  unsigned long now = millis();

  int sensorState = digitalRead(SW420_PIN);

  // Detect one new vibration event.
  bool newVibration =
    (sensorState == SENSOR_ACTIVE_STATE &&
     previousSensorState != SENSOR_ACTIVE_STATE);

  previousSensorState = sensorState;

  if (newVibration && (now - lastDetectionTime >= DEBOUNCE_MS)) {
    lastDetectionTime = now;

    Serial.println("Vibration detected");

    if (!alertActive) {
      // Start a fresh counting window if the previous one expired.
      if (vibrationCount == 0 ||
          now - vibrationWindowStart > VIBRATION_WINDOW_MS) {
        vibrationCount = 0;
        vibrationWindowStart = now;
      }

      vibrationCount++;

      Serial.print("Vibration count: ");
      Serial.println(vibrationCount);

      if (vibrationCount >= VIBRATION_COUNT_FOR_ALERT) {
        alertMode();
      }
    }
  }

  if (alertActive) {
    updateBuzzer();

    // Return to normal only after alarm duration and a stable period.
    if (now - alertStartTime >= MIN_ALERT_TIME_MS &&
        now - lastDetectionTime >= STABLE_TIME_TO_RESET_MS) {
      normalMode();
    }
  }
}
