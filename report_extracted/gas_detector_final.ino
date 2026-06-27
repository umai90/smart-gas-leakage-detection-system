// GAS LEAKAGE DETECTION SYSTEM
// Combined & Generalized Version

#include <LiquidCrystal.h>

// --- PIN CONFIGURATION ---
const int SENSOR_PIN = A0;
const int BUZZER_PIN = 13;
const int G_LED_PIN  = 8;
const int R_LED_PIN  = 9;

// LCD: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// --- SETTINGS ---
const int THRESHOLD   = 300;  // Adjust based on your sensor (200–400)
const int OFFSET      = 50;   // Calibration offset to reduce noise

void setup() {
  Serial.begin(9600);

  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(R_LED_PIN,  OUTPUT);
  pinMode(G_LED_PIN,  OUTPUT);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" GAS DETECTION  ");
  lcd.setCursor(0, 1);
  lcd.print("    SYSTEM      ");
  delay(2000);
  lcd.clear();
}

void loop() {
  int raw   = analogRead(SENSOR_PIN);
  int level = raw - OFFSET;
  if (level < 0) level = 0;

  // Display gas level on LCD
  lcd.setCursor(0, 0);
  lcd.print("Gas Level: ");
  lcd.print(level);
  lcd.print("   ");

  if (level >= THRESHOLD) {
    // --- ALERT STATE ---
    lcd.setCursor(0, 1);
    lcd.print("!! GAS LEAKING !!");
    digitalWrite(R_LED_PIN,  HIGH);
    digitalWrite(G_LED_PIN,  LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("ALERT: GAS LEAKING | Level: " + String(level));
    delay(500);
    digitalWrite(BUZZER_PIN, LOW);
    delay(500);
  } else {
    // --- NORMAL STATE ---
    lcd.setCursor(0, 1);
    lcd.print("   Normal       ");
    digitalWrite(R_LED_PIN,  LOW);
    digitalWrite(G_LED_PIN,  HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("NORMAL | Level: " + String(level));
    delay(100);
  }
}
