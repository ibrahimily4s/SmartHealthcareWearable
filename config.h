#ifndef CONFIG_H
#define CONFIG_H

// Wi-Fi Credentials
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ThingSpeak Settings
const unsigned long CHANNEL_ID = 000000; // Replace with your Channel ID
const char* API_KEY = "YOUR_API_KEY";
const char* SERVER = "api.thingspeak.com";

// Pin Definitions
const int PIN_ECG_LO_PLUS = 4;  // D2 on NodeMCU
const int PIN_ECG_LO_MINUS = 5; // D1 on NodeMCU
const int PIN_ECG_OUTPUT = A0;  // Analog Input
const int PIN_TEMP_SENSOR = 2;  // D4 on NodeMCU (DS18B20)
const int PIN_GPS_RX = 12;      // D6 on NodeMCU (SoftSerial RX)
const int PIN_GPS_TX = 13;      // D7 on NodeMCU (SoftSerial TX)

// Thresholds
const int THRESHOLD_HR_HIGH = 100;
const int THRESHOLD_HR_LOW = 60;
const float THRESHOLD_TEMP_HIGH = 37.5;

#endif
