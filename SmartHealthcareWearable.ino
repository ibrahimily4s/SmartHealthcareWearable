#include "ThingSpeak.h"
#include "config.h"
#include "sensors.h"
#include <ESP8266WiFi.h>

WiFiClient client;

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");

  // Initialize ThingSpeak
  ThingSpeak.begin(client);

  // Initialize Sensors
  setupSensors();
}

void loop() {
  SensorData data = readSensors();

  // Print to Serial for Debugging
  Serial.print("HR: ");
  Serial.print(data.heartRate);
  Serial.print(" | Temp: ");
  Serial.print(data.temperature);
  Serial.print(" | Lat: ");
  Serial.print(data.latitude);
  Serial.print(" | Lon: ");
  Serial.println(data.longitude);

  // Set ThingSpeak Fields
  ThingSpeak.setField(1, data.heartRate);
  ThingSpeak.setField(2, data.temperature);
  ThingSpeak.setField(3, data.latitude);
  ThingSpeak.setField(4, data.longitude);

  // Check Thresholds
  if (data.heartRate > THRESHOLD_HR_HIGH) {
    // In a real app, you might trigger a local buzzer or send a specific alert
    // code
    Serial.println("ALERT: High Heart Rate!");
  }

  // Write to ThingSpeak
  int x = ThingSpeak.writeFields(CHANNEL_ID, API_KEY);
  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  // ThingSpeak requires at least 15 seconds delay between updates
  delay(20000);
}
