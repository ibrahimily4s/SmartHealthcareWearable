#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

struct SensorData {
    int heartRate;
    float temperature;
    float latitude;
    float longitude;
    bool ecgLeadsOff;
};

void setupSensors();
SensorData readSensors();
int calculateHeartRate(int analogValue);
float filterTemperature(float rawTemp);

#endif
