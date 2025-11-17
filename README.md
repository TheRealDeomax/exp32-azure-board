# ESP32 Azure IoT Kit Project

This project demonstrates ESP32 Azure IoT Kit connectivity to Azure IoT Hub using the **built-in OLED display** and sensors, based on the official [Azure IoT Middleware for FreeRTOS samples](https://github.com/Azure-Samples/iot-middleware-freertos-samples).

## Hardware Information (ESP32 Azure IoT Kit)
- **Board**: ESP32-D0WD (revision v1.0) - **ESP32 Azure IoT Kit**
- **MAC Address**: 30:ae:a4:df:55:9c
- **Flash Size**: 4MB
- **Connection Port**: COM8
- **Crystal Frequency**: 40MHz

### Built-in Components
- **OLED Display**: SSD1306 128x64 (I2C: SDA=GPIO25, SCL=GPIO26, Address=0x3C)
- **LEDs**: Azure Status LED (GPIO33), WiFi Status LED (GPIO32)
- **Sensors**: HTS221 (Temperature/Humidity), LPS25H (Pressure), LSM303AGR (Accelerometer/Magnetometer)

## Features
- ✅ **Built-in OLED Display Test** (A-Z alphabet display)
- ✅ **WiFi Connectivity** with visual LED indicators
- ✅ **Azure IoT Hub Integration** framework
- ✅ **Real-time device monitoring**
- ✅ **LED Status Indicators** (WiFi/Azure connection status)
- ✅ **ESP32 Azure IoT Kit optimized configuration**

## Setup Instructions

### Prerequisites
1. Python 3.7 or higher installed
2. **ESP32 Azure IoT Kit** connected to COM8
3. **No external wiring needed** - uses built-in OLED and LEDs

### Quick Start
1. **Run the setup script**:
   ```powershell
   .\setup.ps1
   ```

### Manual Installation
1. Create and activate virtual environment:
   ```powershell
   python -m venv venv
   .\venv\Scripts\Activate.ps1
   ```

2. Install PlatformIO:
   ```powershell
   pip install platformio
   ```

3. Build the project:
   ```powershell
   C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio run
   ```

4. Upload to ESP32:
   ```powershell
   C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio run --target upload
   ```

5. Monitor serial output:
   ```powershell
   C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe -m platformio device monitor --port COM8 --baud 115200
   ```

### Configuration
Before uploading, update the WiFi and Azure credentials in `src/main.cpp`:
```cpp
// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Azure IoT Hub settings
const char* iotHubHostname = "YOUR_IOT_HUB.azure-devices.net";
const char* deviceId = "YOUR_DEVICE_ID";
const char* deviceKey = "YOUR_DEVICE_KEY";
```

## Built-in Hardware Configuration
**No external wiring needed!** The ESP32 Azure IoT Kit has everything built-in:

### OLED Display (Built-in SSD1306)
- **Address**: 0x3C
- **SDA**: GPIO 25
- **SCL**: GPIO 26
- **Size**: 128x64 pixels

### Status LEDs (Built-in)
- **WiFi LED**: GPIO 32 (Blue)
- **Azure LED**: GPIO 33 (Red)

### Sensors (Built-in)
- **HTS221**: Temperature & Humidity sensor
- **LPS25H**: Barometric pressure sensor  
- **LSM303AGR**: 3D accelerometer & magnetometer

## Project Structure
```
├── .venv/           # Python virtual environment
├── include/         # Header files
│   ├── config.h     # Hardware configuration
│   └── credentials_template.h # Credentials template
├── lib/             # Private libraries
├── src/             # Source files
│   └── main.cpp     # Main application (ESP32 Azure IoT Kit optimized)
├── platformio.ini   # PlatformIO configuration (ESP32 Azure IoT Kit)
├── setup.ps1        # Quick setup script
├── Makefile         # Build shortcuts
└── README.md        # This file
```

## Libraries Used
- **Adafruit SSD1306** (Built-in OLED display driver)
- **Adafruit GFX Library** (Graphics primitives)
- **Adafruit BusIO** (I2C/SPI communication)
- **WiFi** (ESP32 built-in WiFi)
- **WiFiClientSecure** (Secure connections for Azure)
- **ArduinoJson** (JSON parsing for Azure IoT)
- **PubSubClient** (MQTT for Azure IoT Hub)

## Testing & Features

### OLED Test (A-Z Display)
The built-in OLED will automatically display:
1. **Startup message** with ESP32 Azure IoT Kit info
2. **A-Z alphabet test** (each letter displayed for 500ms)
3. **System status** (WiFi, Azure connection status)
4. **Device information** (MAC, IP, sensor status)

### LED Indicators
- **WiFi LED (GPIO32)**: 
  - Blinking = Connecting to WiFi
  - Solid ON = WiFi connected
  - OFF = WiFi disconnected
- **Azure LED (GPIO33)**:
  - ON = Azure IoT ready
  - OFF = Azure IoT not initialized

### Serial Monitor Output
```
ESP32 Azure IoT Kit Starting...
Board: ESP32-D0WD (revision v1.0)
MAC: 30:ae:a4:df:55:9c
Flash: 4MB, Port: COM8
Initializing built-in LEDs...
I2C Configuration: SDA=25, SCL=26, Address=0x3C
Built-in OLED display initialized successfully
Displaying letter: A
Displaying letter: B
...
Displaying letter: Z
OLED alphabet test completed!
```

## Azure IoT Hub Integration
This project is prepared for Azure IoT Hub integration using the architecture from the [official Azure samples](https://github.com/Azure-Samples/iot-middleware-freertos-samples/tree/main/demos/projects/ESPRESSIF/aziotkit).

For full Azure integration, you can extend this project with:
- Device Provisioning Service (DPS)
- Azure IoT Plug and Play
- Device Twin properties
- Direct methods
- Telemetry data from built-in sensors

## Troubleshooting
- ✅ **ESP32 Azure IoT Kit** connected to COM8
- ✅ **No external wiring needed** (built-in OLED and LEDs)
- ✅ **Update WiFi credentials** in `src/main.cpp`  
- ✅ **Update Azure IoT Hub settings** in `src/main.cpp`
- ✅ **Check serial monitor** at 115200 baud for detailed logs

## Reference
Based on the official Microsoft Azure IoT samples:
- [Azure IoT Middleware for FreeRTOS - ESP32 Azure IoT Kit](https://github.com/Azure-Samples/iot-middleware-freertos-samples/tree/main/demos/projects/ESPRESSIF/aziotkit)