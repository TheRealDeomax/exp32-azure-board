# Credentials Configuration Template
# Copy this file to credentials.h and update with your actual values

#ifndef CREDENTIALS_H
#define CREDENTIALS_H

// WiFi Configuration - Update with your network details
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Azure IoT Hub Configuration - Update with your Azure IoT Hub details
const char* IOT_HUB_HOSTNAME = "YOUR_IOT_HUB.azure-devices.net";
const char* DEVICE_ID = "YOUR_DEVICE_ID";
const char* DEVICE_KEY = "YOUR_DEVICE_KEY";

#endif // CREDENTIALS_H