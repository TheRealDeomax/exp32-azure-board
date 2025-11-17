#!/usr/bin/env pwsh
# ESP32 Azure IoT Kit - Quick Test and Upload Script

Write-Host "ESP32 Azure IoT Kit - Test & Upload" -ForegroundColor Green
Write-Host "==================================" -ForegroundColor Green

$venvPython = "C:/Users/ChaseN/Documents/ESP32-Azure/exp32-azure-board/.venv/Scripts/python.exe"

Write-Host "Checking ESP32 connection..." -ForegroundColor Yellow
& $venvPython -m platformio device list

Write-Host "`nBuilding ESP32 Azure IoT Kit project..." -ForegroundColor Yellow
& $venvPython -m platformio run

if ($LASTEXITCODE -eq 0) {
    Write-Host "`nBuild successful! Ready to upload." -ForegroundColor Green
    
    $upload = Read-Host "`nUpload to ESP32 Azure IoT Kit? (y/N)"
    if ($upload -eq "y" -or $upload -eq "Y") {
        Write-Host "`nUploading to ESP32..." -ForegroundColor Yellow
        & $venvPython -m platformio run --target upload
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`nUpload successful!" -ForegroundColor Green
            
            $monitor = Read-Host "`nStart serial monitor? (y/N)"
            if ($monitor -eq "y" -or $monitor -eq "Y") {
                Write-Host "`nStarting serial monitor (Ctrl+C to exit)..." -ForegroundColor Yellow
                Write-Host "Watch for the A-Z OLED test and LED indicators!" -ForegroundColor Cyan
                & $venvPython -m platformio device monitor --port COM8 --baud 115200
            }
        } else {
            Write-Host "`nUpload failed!" -ForegroundColor Red
        }
    }
} else {
    Write-Host "`nBuild failed!" -ForegroundColor Red
}

Write-Host "`nESP32 Azure IoT Kit Test Summary:" -ForegroundColor Cyan
Write-Host "- Built-in OLED: A-Z alphabet test" -ForegroundColor White
Write-Host "- WiFi LED (GPIO32): Connection status" -ForegroundColor White  
Write-Host "- Azure LED (GPIO33): Azure IoT status" -ForegroundColor White
Write-Host "- Serial Monitor: Detailed logging at 115200 baud" -ForegroundColor White
Write-Host "`nUpdate WiFi/Azure credentials in src/main.cpp before use!" -ForegroundColor Yellow