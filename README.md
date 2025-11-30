# Smart Healthcare Wearable

This project implements a smart wearable system using the ESP8266 microcontroller. It monitors vital signs and environmental data and transmits them to the ThingSpeak IoT platform.

## Features

- **ECG & Heart Rate Monitoring**: Detects heart rate and checks for leads-off condition (AD8232 sensor).
- **Temperature Sensing**: Measures body or ambient temperature (DS18B20 sensor).
- **GPS Tracking**: Real-time location tracking (NEO-6M GPS module).
- **IoT Connectivity**: Transmits data to ThingSpeak via Wi-Fi.
- **Data Processing**: Includes noise filtering and threshold detection for alerts.

## Hardware Requirements

- ESP8266 (NodeMCU or Wemos D1 Mini)
- AD8232 ECG Sensor
- DS18B20 Temperature Sensor
- NEO-6M GPS Module
- Jumper Wires & Breadboard

## Pin Configuration

| Component | ESP8266 Pin | Description |
|-----------|-------------|-------------|
| ECG Output| A0          | Analog Signal |
| ECG LO+   | D2 (GPIO 4) | Leads Off Detection |
| ECG LO-   | D1 (GPIO 5) | Leads Off Detection |
| Temp Data | D4 (GPIO 2) | DS18B20 Data Line |
| GPS RX    | D6 (GPIO 12)| SoftSerial RX |
| GPS TX    | D7 (GPIO 13)| SoftSerial TX |

## Setup

1.  Install the required libraries in your Arduino IDE:
    - `OneWire`
    - `DallasTemperature`
    - `TinyGPSPlus`
    - `ThingSpeak`
2.  Open `config.h` and update the following:
    - `WIFI_SSID` & `WIFI_PASS`: Your Wi-Fi credentials.
    - `CHANNEL_ID` & `API_KEY`: Your ThingSpeak channel details.
3.  Upload `SmartHealthcareWearable.ino` to your ESP8266.

## Usage

Once powered on, the device will:
1.  Connect to Wi-Fi.
2.  Read sensor data.
3.  Filter noise from the readings.
4.  Send the data to your ThingSpeak channel every 20 seconds.
5.  Print debug info to the Serial Monitor (115200 baud).
