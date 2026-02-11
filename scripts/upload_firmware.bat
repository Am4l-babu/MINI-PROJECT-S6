@echo off
REM Build and upload script for Windows
REM Usage: scripts\upload_firmware.bat [esp32|esp8266|all]

setlocal

set TARGET=%1
if "%TARGET%"=="" set TARGET=all

echo =========================================
echo   Firmware Upload Script
echo =========================================
echo.

REM Check if PlatformIO is installed
where pio >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo [X] PlatformIO not found. Please install it first.
    echo     pip install platformio
    exit /b 1
)

if "%TARGET%"=="esp32" goto upload_esp32
if "%TARGET%"=="esp8266" goto upload_esp8266
if "%TARGET%"=="all" goto upload_all
goto invalid_target

:upload_esp32
echo [i] Building and uploading ESP32 sensor node...
cd firmware\esp32-sensor-node
pio run --target upload
if %ERRORLEVEL% NEQ 0 (
    echo [X] ESP32 upload failed
    exit /b 1
)
cd ..\..
echo [OK] ESP32 upload complete
if "%TARGET%"=="esp32" goto end
echo.

:upload_esp8266
echo [i] Building and uploading ESP8266 controller...
cd firmware\esp8266-controller
pio run --target upload
if %ERRORLEVEL% NEQ 0 (
    echo [X] ESP8266 upload failed
    exit /b 1
)
cd ..\..
echo [OK] ESP8266 upload complete
goto end

:upload_all
call :upload_esp32
call :upload_esp8266
goto end

:invalid_target
echo [X] Invalid target: %TARGET%
echo Usage: %0 [esp32^|esp8266^|all]
exit /b 1

:end
echo.
echo =========================================
echo [OK] All uploads complete!
echo =========================================
echo.
echo Next steps:
echo 1. Open serial monitor: pio device monitor
echo 2. Check MQTT messages
echo.
endlocal
