#include "sensors.h"
#include "config.h"
#include <DallasTemperature.h>
#include <OneWire.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// Sensor Objects
OneWire oneWire(PIN_TEMP_SENSOR);
DallasTemperature tempSensor(&oneWire);
TinyGPSPlus gps;
SoftwareSerial gpsSerial(PIN_GPS_RX, PIN_GPS_TX);

// Variables for filtering
const int NUM_READINGS = 10;
int readings[NUM_READINGS];
int readIndex = 0;
long total = 0;
int average = 0;

void setupSensors() {
  pinMode(PIN_ECG_LO_PLUS, INPUT);
  pinMode(PIN_ECG_LO_MINUS, INPUT);

  tempSensor.begin();
  gpsSerial.begin(9600);

  // Initialize smoothing array
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[i] = 0;
  }
}

SensorData readSensors() {
  SensorData data;

  // 1. ECG / Heart Rate
  if (digitalRead(PIN_ECG_LO_PLUS) == 1 || digitalRead(PIN_ECG_LO_MINUS) == 1) {
    data.ecgLeadsOff = true;
    data.heartRate = 0;
  } else {
    data.ecgLeadsOff = false;
    int analogVal = analogRead(PIN_ECG_OUTPUT);
    data.heartRate = calculateHeartRate(analogVal);
  }

  // 2. Temperature
  tempSensor.requestTemperatures();
  float rawTemp = tempSensor.getTempCByIndex(0);
  data.temperature = filterTemperature(rawTemp);

  // 3. GPS
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isValid()) {
    data.latitude = gps.location.lat();
    data.longitude = gps.location.lng();
  } else {
    data.latitude = 0.0;
    data.longitude = 0.0;
  }

  return data;
}

int calculateHeartRate(int analogValue) {
  // Simple Moving Average Filter
  total = total - readings[readIndex];
  readings[readIndex] = analogValue;
  total = total + readings[readIndex];
  readIndex = readIndex + 1;

  if (readIndex >= NUM_READINGS) {
    readIndex = 0;
  }

  average = total / NUM_READINGS;

  // Basic threshold detection for peak counting would go here
  // For this example, we map the analog value to a dummy HR range for
  // demonstration In a real scenario, you'd measure time between peaks (R-R
  // interval)
  return map(average, 0, 1024, 60, 100);
}

float filterTemperature(float rawTemp) {
  // Simple bounds check to discard noise
  if (rawTemp < -50 || rawTemp > 100) {
    return 0.0;
  }
  return rawTemp;
}
