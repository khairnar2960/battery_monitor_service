@echo off
REM Batch file to start Battery Monitor Service
REM MUST BE RUN AS ADMINISTRATOR

echo Starting Battery Monitor Service...
sc.exe start BatteryMonitorService

if %ERRORLEVEL% EQU 0 (
    echo Service started successfully!
) else (
    echo Failed to start service!
    echo Make sure the service is installed and you have administrator privileges.
)

echo.
pause
