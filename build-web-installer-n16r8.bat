@echo off
setlocal EnableExtensions EnableDelayedExpansion

echo === Building experimental AdBlock-ESP32 ESP32-S3 N16R8 firmware ===
set "CLI=%ProgramFiles%\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
if not exist "%CLI%" set "CLI=%LOCALAPPDATA%\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
if not exist "%CLI%" (
  echo ERROR: arduino-cli.exe not found. Install Arduino IDE 2.x first.
  if not defined ADBLOCK_ESP32_NO_PAUSE pause
  exit /b 1
)

set "CORE_PARTITIONS="
for /d %%V in ("%LOCALAPPDATA%\Arduino15\packages\esp32\hardware\esp32\*") do if exist "%%V\tools\partitions\boot_app0.bin" set "CORE_PARTITIONS=%%V\tools\partitions\"
if not defined CORE_PARTITIONS (
  echo ERROR: ESP32 Arduino core partition directory not found.
  if not defined ADBLOCK_ESP32_NO_PAUSE pause
  exit /b 1
)

set "STAGE_DIR=%TEMP%\adblock-esp32_stage_n16r8\AdBlock"
set "OUT_DIR=%TEMP%\adblock-esp32_stage_n16r8\out"
set "TARGET_DIR=docs\firmware\esp32s3-n16r8"

if exist "%STAGE_DIR%" rmdir /S /Q "%STAGE_DIR%"
if exist "%OUT_DIR%" rmdir /S /Q "%OUT_DIR%"
mkdir "%STAGE_DIR%"
mkdir "%OUT_DIR%"
if not exist "%TARGET_DIR%" mkdir "%TARGET_DIR%"

copy /Y "%~dp0*.ino" "%STAGE_DIR%\" >nul
copy /Y "%~dp0*.h" "%STAGE_DIR%\" >nul
copy /Y "%~dp0partitions_n16r8.csv" "%STAGE_DIR%\partitions.csv" >nul
if errorlevel 1 goto :fail

REM N16R8 uses Quad SPI flash and Octal PSRAM.
"%CLI%" compile --fqbn "esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=dio,FlashSize=16M,PartitionScheme=no_ota,PSRAM=opi" --build-property "upload.maximum_size=1572864" --build-property "compiler.c.extra_flags=-ffile-prefix-map=%USERPROFILE%=." --build-property "compiler.cpp.extra_flags=-DADBLOCK_ESP32_ENABLE_OTA -ffile-prefix-map=%USERPROFILE%=." --output-dir "%OUT_DIR%" "%STAGE_DIR%"
if errorlevel 1 goto :fail

set "BOOT_APP0="
for /d %%V in ("%LOCALAPPDATA%\Arduino15\packages\esp32\hardware\esp32\*") do if exist "%%V\tools\partitions\boot_app0.bin" set "BOOT_APP0=%%V\tools\partitions\boot_app0.bin"
if not defined BOOT_APP0 goto :fail

copy /Y "%OUT_DIR%\AdBlock.ino.bootloader.bin" "%TARGET_DIR%\bootloader.bin" >nul
copy /Y "%OUT_DIR%\AdBlock.ino.partitions.bin" "%TARGET_DIR%\partitions.bin" >nul
copy /Y "%OUT_DIR%\AdBlock.ino.bin" "%TARGET_DIR%\adblock-esp32.bin" >nul
copy /Y "%BOOT_APP0%" "%TARGET_DIR%\boot_app0.bin" >nul
if errorlevel 1 goto :fail

echo.
echo [OK] Experimental S3 N16R8 binaries written to %TARGET_DIR%\
call :cleanup
if not defined ADBLOCK_ESP32_NO_PAUSE pause
exit /b 0

:fail
echo ERROR: N16R8 build failed. Existing published firmware was not changed.
call :cleanup
if not defined ADBLOCK_ESP32_NO_PAUSE pause
exit /b 1

:cleanup
if exist "%STAGE_DIR%" rmdir /S /Q "%STAGE_DIR%"
if exist "%OUT_DIR%" rmdir /S /Q "%OUT_DIR%"
exit /b 0
