@echo off
REM Batch file to uninstall Battery Monitor Service
REM MUST BE RUN AS ADMINISTRATOR

echo ========================================
echo Battery Monitor Service - Uninstallation
echo ========================================
echo.

REM Check for administrator privileges
net session >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: This script must be run as Administrator!
    echo Right-click on uninstall_service.bat and select "Run as administrator"
    echo.
    pause
    exit /b 1
)

echo Stopping service...
sc.exe stop BatteryMonitorService
timeout /t 3 /nobreak >nul

echo.
echo Deleting service...
sc.exe delete BatteryMonitorService

if %ERRORLEVEL% NEQ 0 (
    echo WARNING: Service deletion may have failed.
    echo The service might not be installed.
)

echo.
echo Removing service files...
echo.
set /p CONFIRM="Do you want to delete C:\BatteryMonitor directory? (Y/N): "

if /i "%CONFIRM%"=="Y" (
    if exist "C:\BatteryMonitor" (
        rmdir /S /Q "C:\BatteryMonitor"
        echo Deleted: C:\BatteryMonitor
    )
) else (
    echo Service files kept in: C:\BatteryMonitor
    echo You can delete them manually if needed.
)

echo.
echo ========================================
echo Uninstallation Complete!
echo ========================================
echo.
pause
