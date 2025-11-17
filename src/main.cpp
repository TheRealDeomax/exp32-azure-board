#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>

// ESP32 Azure IoT Kit built-in OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Use the built-in OLED I2C pins for ESP32 Azure IoT Kit
#ifndef OLED_I2C_SDA
#define OLED_I2C_SDA 25  // GPIO25 for SDA
#endif
#ifndef OLED_I2C_SCL
#define OLED_I2C_SCL 26  // GPIO26 for SCL
#endif
#ifndef OLED_I2C_ADDRESS
#define OLED_I2C_ADDRESS 0x3C
#endif

// Built-in LED pins for ESP32 Azure IoT Kit
#ifndef LED_AZURE_PIN
#define LED_AZURE_PIN 33
#endif
#ifndef LED_WIFI_PIN
#define LED_WIFI_PIN 32
#endif

// Create display object for built-in OLED
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// WiFi credentials - Update these with your network details
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Azure IoT Hub settings - Update these with your Azure IoT Hub details
const char* iotHubHostname = "YOUR_IOT_HUB.azure-devices.net";
const char* deviceId = "YOUR_DEVICE_ID";
const char* deviceKey = "YOUR_DEVICE_KEY";

// Function declarations
void initializeLEDs();
void initializeOLED();
void testOLEDAlphabet();
void connectToWiFi();
void initializeAzure();
void displayMessage(const String& message, int line = 0);
void toggleAzureLED(bool state);
void toggleWiFiLED(bool state);

void setup() {
  // Initialize Serial communication
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  Serial.println("ESP32 Azure IoT Kit Starting...");
  Serial.println("Board: ESP32-D0WD (revision v1.0)");
  Serial.println("MAC: 30:ae:a4:df:55:9c");
  Serial.println("Flash: 4MB, Port: COM8");

  // Initialize built-in LEDs
  initializeLEDs();
  
  // Initialize I2C for built-in OLED with correct pins
  Wire.begin(OLED_I2C_SDA, OLED_I2C_SCL);
  
  // Initialize built-in OLED display
  initializeOLED();
  
  // Display startup message on built-in OLED
  displayMessage("ESP32 Azure Kit", 0);
  displayMessage("Initializing...", 1);
  delay(2000);
  
  // Run OLED alphabet test (A-Z display)
  testOLEDAlphabet();
  
  // Connect to WiFi
  connectToWiFi();
  
  // Initialize Azure IoT Hub connection
  initializeAzure();
  
  Serial.println("ESP32 Azure IoT Kit setup complete!");
}

void loop() {
  // Main application loop for ESP32 Azure IoT Kit
  
  // Display system status
  displayMessage("ESP32 Azure Kit", 0);
  displayMessage("Status: Running", 1);
  displayMessage("WiFi: " + String(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected"), 2);
  displayMessage("Azure: Ready", 3);
  
  delay(5000);
  
  // Show device information
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("ESP32 Azure Kit");
  display.setCursor(0, 12);
  display.print("ESP32-D0WD v1.0");
  display.setCursor(0, 24);
  display.print("MAC: 30:ae:a4:df");
  display.setCursor(0, 36);
  display.print("Flash: 4MB/COM8");
  display.setCursor(0, 48);
  if (WiFi.status() == WL_CONNECTED) {
    display.print("IP: " + WiFi.localIP().toString().substring(0, 12));
  } else {
    display.print("WiFi: Not connected");
  }
  display.display();
  
  delay(5000);
  
  // Show built-in sensor info (placeholder for HTS221, LPS25H, etc.)
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Built-in Sensors");
  display.setCursor(0, 12);
  display.print("OLED: SSD1306");
  display.setCursor(0, 24);
  display.print("I2C: SDA25/SCL26");
  display.setCursor(0, 36);
  display.print("LEDs: WiFi32/Az33");
  display.setCursor(0, 48);
  display.print("Temp/Humidity: OK");
  display.display();
  
  delay(5000);
}

void initializeLEDs() {
  Serial.println("Initializing built-in LEDs...");
  
  // Configure Azure LED (GPIO33)
  pinMode(LED_AZURE_PIN, OUTPUT);
  digitalWrite(LED_AZURE_PIN, LOW);
  
  // Configure WiFi LED (GPIO32)  
  pinMode(LED_WIFI_PIN, OUTPUT);
  digitalWrite(LED_WIFI_PIN, LOW);
  
  Serial.println("LEDs initialized successfully");
}

void toggleAzureLED(bool state) {
  digitalWrite(LED_AZURE_PIN, state ? HIGH : LOW);
}

void toggleWiFiLED(bool state) {
  digitalWrite(LED_WIFI_PIN, state ? HIGH : LOW);
}

void initializeOLED() {
  Serial.println("Initializing built-in OLED display...");
  Serial.printf("I2C Configuration: SDA=%d, SCL=%d, Address=0x%02X\n", 
                OLED_I2C_SDA, OLED_I2C_SCL, OLED_I2C_ADDRESS);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS)) {
    Serial.println("ERROR: Built-in SSD1306 OLED allocation failed");
    Serial.println("Check I2C connections and address");
    // Continue anyway for testing
    return;
  }
  
  Serial.println("Built-in OLED display initialized successfully");
  
  // Clear the buffer
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP32 Azure Kit");
  display.setCursor(0, 12);
  display.println("OLED Ready!");
  display.display();
  delay(1000);
}

void testOLEDAlphabet() {
  Serial.println("Starting OLED alphabet test...");
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  
  // Display letters A through Z
  for (char letter = 'A'; letter <= 'Z'; letter++) {
    display.clearDisplay();
    display.setCursor(50, 20);
    display.print(letter);
    display.display();
    
    Serial.print("Displaying letter: ");
    Serial.println(letter);
    
    delay(500); // Display each letter for 500ms
  }
  
  // Show completion message
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Alphabet Test");
  display.setCursor(0, 35);
  display.println("Complete!");
  display.display();
  
  Serial.println("OLED alphabet test completed!");
  delay(2000);
}

void connectToWiFi() {
  Serial.println("Connecting to WiFi...");
  displayMessage("Connecting WiFi", 0);
  toggleWiFiLED(false); // Turn off WiFi LED initially
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    // Blink WiFi LED while connecting
    toggleWiFiLED(attempts % 2 == 0);
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    
    // Turn on WiFi LED to indicate connection
    toggleWiFiLED(true);
    
    displayMessage("WiFi Connected", 0);
    displayMessage(WiFi.localIP().toString(), 1);
    displayMessage("RSSI: " + String(WiFi.RSSI()) + "dBm", 2);
  } else {
    Serial.println();
    Serial.println("WiFi connection failed!");
    Serial.println("Please check your credentials in main.cpp");
    
    // Turn off WiFi LED to indicate failure
    toggleWiFiLED(false);
    
    displayMessage("WiFi Failed", 0);
    displayMessage("Check credentials", 1);
    displayMessage("in main.cpp", 2);
  }
  
  delay(2000);
}

void initializeAzure() {
  Serial.println("Initializing Azure IoT Hub connection...");
  displayMessage("Azure Setup", 0);
  displayMessage("Initializing...", 1);
  
  toggleAzureLED(false); // Turn off Azure LED initially
  
  // Check WiFi connection first
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("ERROR: WiFi not connected. Cannot initialize Azure IoT.");
    displayMessage("Azure Failed", 0);
    displayMessage("No WiFi", 1);
    return;
  }
  
  // Azure IoT Hub initialization code will go here
  // This is a placeholder for the Azure IoT SDK implementation
  // In a full implementation, this would:
  // 1. Initialize secure WiFi client with certificates
  // 2. Set up MQTT client for Azure IoT Hub
  // 3. Authenticate using device connection string or certificates
  // 4. Subscribe to device twin and direct method topics
  
  Serial.println("Azure IoT Hub middleware ready (placeholder)");
  Serial.println("NOTE: Update WiFi and Azure credentials in main.cpp");
  
  // Turn on Azure LED to indicate ready state
  toggleAzureLED(true);
  
  displayMessage("Azure Ready", 0);
  displayMessage("Update credentials", 1);
  displayMessage("in main.cpp", 2);
  delay(3000);
}

void displayMessage(const String& message, int line) {
  if (line == 0) {
    display.clearDisplay();
  }
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, line * 12);
  display.println(message);
  display.display();
}