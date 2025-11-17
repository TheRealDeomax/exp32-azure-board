ESP32 Board Information (COM8)
Based on the esptool commands, here's the detailed information about your ESP32 board connected to COM8:

Hardware Details:
Chip Type: ESP32-D0WD (revision v1.0)
MAC Address: 30:ae:a4:df:55:9c
Crystal Frequency: 40MHz
Flash Voltage: 3.3V (set by strapping pin)
Capabilities:
Wi-Fi: Enabled
Bluetooth: Enabled
Cores: Dual Core + LP Core
Max CPU Frequency: 240MHz
eFuse Features: Vref calibration in eFuse
Coding Scheme: None
Flash Memory:
Flash Size: 4MB
Flash Manufacturer ID: 20
Flash Device ID: 4016
Flash Status: 0x0200
Connection Details:
Port: COM8
Bridge Chip: Silicon Labs CP210x USB to UART Bridge
Device ID: USB\VID_10C4&PID_EA60\0001
Note about PlatformIO vs ESP-IDF:
This project uses ESP-IDF (Espressif IoT Development Framework) rather than PlatformIO. The equivalent commands I used are:

PlatformIO equivalent: pio device list → ESP-IDF: esptool --port COM8 chip_id
PlatformIO equivalent: pio device monitor → ESP-IDF: idf.py monitor -p COM8