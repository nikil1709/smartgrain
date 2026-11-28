/*
 * Smart Grain Guard — Arduino Uno R3 Firmware (Updated for Multi-Zone Platform)
 * Preserves existing hardware pin assignments:
 *   - DHT11 Temp & Humidity Sensor : Digital Pin 3
 *   - Resistive Moisture Sensor    : Analog Pin A0
 *   - Red Indicator Bulb / LED     : Digital Pin 4
 *   - Green Indicator Bulb / LED   : Digital Pin 5
 *
 * Serial Baud Rate: 9600
 * Outbound Telemetry: "Temp: 30.20 C | Humidity: 58.00 % | Moisture: 960"
 *                     "DHT11: ERROR" (when DHT11 read fails)
 * Inbound Commands from Web Serial:
 *   'R' or '1' -> Red Indicator ON, Green OFF   (ACK:RED_ON)
 *   'G' or '0' -> Green Indicator ON, Red OFF   (ACK:GREEN_ON)
 *   'A' or 'U' -> Both OFF (Uncertain fallback) (ACK:UNCERTAIN_OFF)
 */

#include <DHT.h>

#define DHTPIN 3
#define DHTTYPE DHT11
#define MOISTURE_PIN A0
#define RED_LED_PIN 4
#define GREEN_LED_PIN 5

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastTelemetryMs = 0;
const unsigned long TELEMETRY_INTERVAL_MS = 2000;

void setIndicators(bool redOn, bool greenOn) {
  digitalWrite(RED_LED_PIN, redOn ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, greenOn ? HIGH : LOW);
}

void handleSerialCommands() {
  while (Serial.available() > 0) {
    char cmd = (char)Serial.read();
    if (cmd == '\r' || cmd == '\n' || cmd == ' ') {
      continue;
    }
    if (cmd == '1' || cmd == 'R' || cmd == 'r') {
      setIndicators(true, false);
      Serial.println("ACK:RED_ON");
    } else if (cmd == '0' || cmd == 'G' || cmd == 'g') {
      setIndicators(false, true);
      Serial.println("ACK:GREEN_ON");
    } else if (cmd == 'A' || cmd == 'a' || cmd == 'U' || cmd == 'u') {
      // Safe uncertain fallback: do not falsely light Green when state is uncertain
      setIndicators(false, false);
      Serial.println("ACK:UNCERTAIN_OFF");
    } else {
      Serial.print("ERR:UNKNOWN_CMD:");
      Serial.println(cmd);
    }
  }
}

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  // Start in safe uncertain state (both bulbs OFF) until host decision rule runs
  setIndicators(false, false);
  Serial.println("SYS:SMART_GRAIN_GUARD_READY");
}

void loop() {
  handleSerialCommands();

  unsigned long now = millis();
  if (now - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = now;

    float humidity = dht.readHumidity();
    float tempC = dht.readTemperature();
    int moistureRaw = analogRead(MOISTURE_PIN);

    if (isnan(humidity) || isnan(tempC)) {
      Serial.print("DHT11: ERROR | Moisture: ");
      Serial.println(moistureRaw);
    } else {
      Serial.print("Temp: ");
      Serial.print(tempC, 2);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity, 2);
      Serial.print(" % | Moisture: ");
      Serial.println(moistureRaw);
    }
  }
}
