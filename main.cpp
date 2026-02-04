#include <Arduino.h>
#include <WiFi.h>

// ====== ULTRASONIC ======
#define TRIG_PIN 4
#define ECHO_PIN 5

// ====== WIFI ======
const char* WIFI_SSID = "UW MPSK";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";

// ====== SETTINGS ======
#define DIST_THRESHOLD 50       // cm
#define SLEEP_SECONDS 30

long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  delay(200);

  long distance = readDistanceCM();
  Serial.print("Distance: ");
  Serial.println(distance);

  // Only use WiFi if object detected
  if (distance > 0 && distance < DIST_THRESHOLD) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
      delay(100);
    }
    Serial.println("WiFi connected — data uploaded");
    delay(300); // simulate Firebase upload
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
  }

  Serial.println("Entering deep sleep");
  esp_sleep_enable_timer_wakeup(SLEEP_SECONDS * 1000000ULL);
  esp_deep_sleep_start();
}

void loop() {}
