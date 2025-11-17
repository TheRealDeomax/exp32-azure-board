#!/usr/bin/env pwsh
# ESP32 Azure IoT Project Setup and Build Script

Write-Host "ESP32 Azure IoT Project Setup" -ForegroundColor Green
Write-Host "============================" -ForegroundColor Green

# Check if virtual environment exists
if (!(Test-Path "venv")) {
    Write-Host "Creating Python virtual environment..." -ForegroundColor Yellow
    python -m venv venv
}

# Activate virtual environment
Write-Host "Activating virtual environment..." -ForegroundColor Yellow
& ".\venv\Scripts\Activate.ps1"

# Check if PlatformIO is installed
$venvPython = ".\venv\Scripts\python.exe"

Write-Host "Building ESP32 project..." -ForegroundColor Yellow
& $venvPython -m platformio run

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Cyan
    Write-Host "1. Update WiFi credentials in src/main.cpp" -ForegroundColor White
    Write-Host "2. Update Azure IoT Hub settings in src/main.cpp" -ForegroundColor White
    Write-Host "3. Connect OLED display to ESP32:" -ForegroundColor White
    Write-Host "   - VCC -> 3.3V" -ForegroundColor Gray
    Write-Host "   - GND -> GND" -ForegroundColor Gray
    Write-Host "   - SDA -> GPIO 21" -ForegroundColor Gray
    Write-Host "   - SCL -> GPIO 22" -ForegroundColor Gray
    Write-Host "4. Upload to ESP32:" -ForegroundColor White
    Write-Host "   $venvPython -m platformio run --target upload" -ForegroundColor Gray
    Write-Host "5. Monitor serial output:" -ForegroundColor White
    Write-Host "   $venvPython -m platformio device monitor --port COM8 --baud 115200" -ForegroundColor Gray
} else {
    Write-Host "Build failed! Please check the errors above." -ForegroundColor Red
}