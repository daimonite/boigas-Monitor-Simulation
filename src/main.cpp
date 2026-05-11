#include <Arduino.h>

/*
  ============================================================
  PROJECT 6 — Biogas Plant Monitoring System
  Arduino Uno Version — Wokwi VS Code Simulation
  ============================================================
*/

// ── LIBRARIES ─────────────────────────────────────────────
#include <OneWire.h>
#include <DallasTemperature.h>

// ── PIN NUMBERS ───────────────────────────────────────────
#define TEMP_PIN      4
#define PRESSURE_PIN  A0
#define LED_PIN       13

// ── ALERT THRESHOLDS ─────────────────────────────────────
#define TEMP_HIGH     45.0
#define TEMP_LOW      25.0
#define PRESS_HIGH     1.8
#define PRESS_LOW      0.8

// ── SENSOR SETUP ─────────────────────────────────────────
OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

// ── COUNTER ──────────────────────────────────────────────
int readingNumber = 0;

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);

  sensors.begin();

  delay(500);

  Serial.println("================================");
  Serial.println("  BIOGAS MONITOR v1.0          ");
  Serial.println("================================");
}

// ============================================================
// READ TEMPERATURE
// ============================================================
float readTemperature() {
  sensors.requestTemperatures();

  float temp = sensors.getTempCByIndex(0);

  if (temp == -127.0) {
    Serial.println("DS18B20 not found!");
    return 30.0;
  }

  return temp;
}

// ============================================================
// READ PRESSURE
// ============================================================
float readPressure() {

  int raw = analogRead(PRESSURE_PIN);

  float pressure = (raw / 1023.0) * 3.0;

  return pressure;
}

// ============================================================
// CHECK ALERTS
// ============================================================
String getAlert(float temp, float pressure) {

  if (temp > TEMP_HIGH) {
    return "HIGH_TEMP";
  }

  if (temp < TEMP_LOW) {
    return "LOW_TEMP";
  }

  if (pressure > PRESS_HIGH) {
    return "HIGH_PRESSURE";
  }

  if (pressure < PRESS_LOW) {
    return "LOW_PRESSURE";
  }

  return "OK";
}

// ============================================================
// PRINT ACTION
// ============================================================
void printAction(String alert) {

  if (alert == "HIGH_TEMP") {

    Serial.println("ACTION: Reduce feedstock input");

  } else if (alert == "LOW_TEMP") {

    Serial.println("ACTION: Add insulation");

  } else if (alert == "HIGH_PRESSURE") {

    Serial.println("ACTION: Check gas outlet pipes");

  } else if (alert == "LOW_PRESSURE") {

    Serial.println("ACTION: GAS LEAK SUSPECTED");
  }
}

// ============================================================
// MAIN LOOP
// ============================================================
void loop() {

  readingNumber++;

  float temperature = readTemperature();

  float pressure = readPressure();

  String alert = getAlert(temperature, pressure);

  Serial.print("Reading #");
  Serial.println(readingNumber);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" kPa");

  Serial.print("Alert: ");
  Serial.println(alert);

  if (alert != "OK") {
    printAction(alert);
  }

  Serial.println();

  digitalWrite(LED_PIN, HIGH);

  delay(150);

  digitalWrite(LED_PIN, LOW);

  delay(4850);
}