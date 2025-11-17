# Build and Upload Scripts for ESP32 Azure IoT Project

## Build the project
build:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio run

## Upload to ESP32
upload:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio run --target upload

## Monitor serial output
monitor:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio device monitor --port COM8 --baud 115200

## Clean build files
clean:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio run --target clean

## Install/update libraries
libs:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio lib install

## Check board info
info:
	C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio device list

.PHONY: build upload monitor clean libs info