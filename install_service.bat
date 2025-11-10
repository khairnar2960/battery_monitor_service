@echo off
REM Batch file to install Battery Monitor Service
REM MUST BE RUN AS ADMINISTRATOR

echo ========================================
echo Battery Monitor Service - Installation
echo ========================================
echo.

REM Check for administrator privileges
net session >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: This script must be run as Administrator!
    echo Right-click on install_service.bat and select "Run as administrator"
    echo.
    pause
    exit /b 1
)

REM Check if executable exists
if not exist BatteryMonitorService.exe (
    echo ERROR: BatteryMonitorService.exe not found!
    echo Please compile the service first using compile.bat
    echo.
    pause
    exit /b 1
)

echo Creating service directory...
if not exist "C:\BatteryMonitor" (
    mkdir "C:\BatteryMonitor"
    echo Created: C:\BatteryMonitor
)

echo.
echo Copying executable...
copy /Y BatteryMonitorService.exe "C:\BatteryMonitor\BatteryMonitorService.exe"

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Failed to copy executable!
    pause
    exit /b 1
)

echo.
echo Installing Windows Service...
sc.exe create BatteryMonitorService binPath= "C:\BatteryMonitor\BatteryMonitorService.exe" DisplayName= "Battery Monitor Service" start= auto

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Service installation failed!
    echo The service may already exist.
    echo Run uninstall_service.bat first, then try again.
    echo.
    pause
    exit /b 1
)

echo.
echo Setting service description...
sc.exe description BatteryMonitorService "Monitors battery status and alerts on low/full battery"

echo.
echo Starting service...
sc.exe start BatteryMonitorService

if %ERRORLEVEL% NEQ 0 (
    echo WARNING: Service started but may have encountered issues.
    echo Check the log file: C:\BatteryMonitor\battery_log.txt
)

echo.
echo ========================================
echo Installation Complete!
echo ========================================
echo.
echo Service Name: BatteryMonitorService
echo Display Name: Battery Monitor Service
echo Executable: C:\BatteryMonitor\BatteryMonitorService.exe
echo Log File: C:\BatteryMonitor\battery_log.txt
echo Startup Type: Automatic
echo.
echo The service is now running and will start automatically with Windows.
echo.
echo To check service status, open Services (services.msc)
echo To view logs: notepad C:\BatteryMonitor\battery_log.txt
echo.
pause
