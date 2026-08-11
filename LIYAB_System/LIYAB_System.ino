/**
 * LIYAB System - Fire & Smoke Detection with SMS Alert
 * 
 * Hardware: Arduino Uno/Nano, MQ-2 Smoke Sensor, IR Flame Sensor,
 *           SIM800L/SIM900 GSM Module, 16x2 I2C LCD, Buzzer, LEDs
 * 
 * Author: Matthew Laxamana (@Bootloader1z)
 * Version: 2.0.0
 */

#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>

// ============ PIN CONFIGURATION ============
#define PIN_RED_LED     6
#define PIN_GREEN_LED   4
#define PIN_BUZZER      5
#define PIN_SMOKE       A0
#define PIN_FLAME       2
#define PIN_SIM_RX      0
#define PIN_SIM_TX      1

// ============ SETTINGS ============
#define SMOKE_THRESHOLD     250       // Analog threshold for smoke detection
#define LCD_ADDRESS         0x27      // I2C address for LCD
#define LCD_COLS            16
#define LCD_ROWS            2
#define BAUD_RATE           9600
#define ALERT_COOLDOWN      60000UL   // 60 seconds between SMS alerts (prevent spam)
#define ALARM_DURATION      5000      // Buzzer on time (ms)
#define LOOP_DELAY          500       // Main loop interval (ms)

// ============ EMERGENCY CONTACTS ============
// Replace with your actual phone numbers (international format)
const char PHONE_SMS[]  = "+63XXXXXXXXXX";   // SMS recipient
const char PHONE_CALL[] = "+63XXXXXXXXXX";   // Auto-dial number

// ============ OBJECTS ============
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
SoftwareSerial sim(PIN_SIM_RX, PIN_SIM_TX);

// ============ STATE ============
unsigned long lastAlertTime = 0;    // Timestamp of last SMS sent
bool alertSent = false;             // Flag to prevent repeat alerts

// ============ SETUP ============
void setup() {
  // Initialize serial
  Serial.begin(BAUD_RATE);
  sim.begin(BAUD_RATE);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();

  // Pin modes
  pinMode(PIN_RED_LED, OUTPUT);
  pinMode(PIN_GREEN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_SMOKE, INPUT);
  pinMode(PIN_FLAME, INPUT);

  // Initial safe state
  setAlarmState(false);

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("LIYAB System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  Serial.println(F("LIYAB System v2.0 - Ready"));
}

// ============ MAIN LOOP ============
void loop() {
  int smokeLevel = analogRead(PIN_SMOKE);
  bool flameDetected = (digitalRead(PIN_FLAME) == LOW);

  // Display current readings
  updateLCD(smokeLevel, flameDetected);

  // Log to serial
  Serial.print(F("Smoke: "));
  Serial.print(smokeLevel);
  Serial.print(F(" | Flame: "));
  Serial.println(flameDetected ? F("DETECTED") : F("None"));

  // Check for danger
  if (smokeLevel > SMOKE_THRESHOLD || flameDetected) {
    handleAlarm(smokeLevel, flameDetected);
  } else {
    handleSafe();
  }

  delay(LOOP_DELAY);
}

// ============ ALARM HANDLING ============
void handleAlarm(int smokeLevel, bool flameDetected) {
  setAlarmState(true);

  // Send SMS only if cooldown has passed (prevent SMS spam)
  unsigned long now = millis();
  if (!alertSent || (now - lastAlertTime > ALERT_COOLDOWN)) {
    String message = buildAlertMessage(smokeLevel, flameDetected);
    sendSMS(message);
    makeCall();
    lastAlertTime = now;
    alertSent = true;
  }
}

void handleSafe() {
  setAlarmState(false);
  alertSent = false;  // Reset so next detection triggers alert
}

void setAlarmState(bool danger) {
  if (danger) {
    digitalWrite(PIN_RED_LED, HIGH);
    digitalWrite(PIN_GREEN_LED, LOW);
    digitalWrite(PIN_BUZZER, HIGH);
  } else {
    digitalWrite(PIN_RED_LED, LOW);
    digitalWrite(PIN_GREEN_LED, HIGH);
    digitalWrite(PIN_BUZZER, LOW);
  }
}

// ============ ALERT MESSAGE ============
String buildAlertMessage(int smokeLevel, bool flameDetected) {
  String msg = "LIYAB ALERT!\n";
  if (flameDetected) {
    msg += "FLAME DETECTED!\n";
  }
  if (smokeLevel > SMOKE_THRESHOLD) {
    msg += "Smoke Level: " + String(smokeLevel) + "\n";
  }
  msg += "Immediate action required!";
  return msg;
}

// ============ LCD DISPLAY ============
void updateLCD(int smokeLevel, bool flameDetected) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smoke: ");
  lcd.print(smokeLevel);

  lcd.setCursor(0, 1);
  if (flameDetected) {
    lcd.print("! FLAME DETECT !");
  } else if (smokeLevel > SMOKE_THRESHOLD) {
    lcd.print("! SMOKE HIGH !");
  } else {
    lcd.print("Status: Safe");
  }
}

// ============ GSM FUNCTIONS ============
void sendSMS(String message) {
  Serial.println(F("Sending SMS..."));

  sim.print(F("AT+CMGF=1\r"));
  waitForResponse();
  delay(1000);

  sim.print(F("AT+CMGS=\""));
  sim.print(PHONE_SMS);
  sim.println(F("\""));
  waitForResponse();
  delay(1000);

  sim.println(message);
  delay(500);

  sim.write(26);  // Ctrl+Z to send
  waitForResponse();
  delay(3000);

  Serial.println(F("SMS sent."));
}

void makeCall() {
  Serial.println(F("Dialing emergency contact..."));

  sim.print(F("ATD"));
  sim.print(PHONE_CALL);
  sim.println(F(";"));
  waitForResponse();

  delay(ALARM_DURATION);

  // Hang up after alarm duration
  sim.println(F("ATH"));
  waitForResponse();

  Serial.println(F("Call ended."));
}

void waitForResponse() {
  delay(500);
  while (Serial.available()) {
    sim.write(Serial.read());
  }
  while (sim.available()) {
    Serial.write(sim.read());
  }
}
