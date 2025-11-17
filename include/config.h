// Configuration header file for ESP32 Azure IoT Project
#ifndef CONFIG_H
#define CONFIG_H

// OLED Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// I2C Configuration
#define SDA_PIN 21
#define SCL_PIN 22

// WiFi Configuration
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// Azure IoT Hub Configuration
extern const char* IOT_HUB_HOSTNAME;
extern const char* DEVICE_ID;
extern const char* DEVICE_KEY;

// Serial Configuration
#define SERIAL_BAUD_RATE 115200

// Timing Configuration
#define WIFI_TIMEOUT_MS 10000
#define AZURE_RECONNECT_DELAY_MS 5000
#define OLED_REFRESH_DELAY_MS 100

#endif // CONFIG_H