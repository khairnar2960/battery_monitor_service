# Battery Monitor Service for Windows 11

A Windows service written in C that monitors battery percentage and charging status, provides low/full battery notifications, and runs as a background service.

## Features

- ✅ Real-time battery percentage monitoring
- ✅ Charging/discharging status detection
- ✅ Low battery alerts (< 20%)
- ✅ Critical battery alerts (< 5%)
- ✅ Full battery alerts (100%)
- ✅ AC power connection/disconnection notifications
- ✅ Runs as Windows background service
- ✅ Automatic startup with Windows
- ✅ Detailed logging to file

## System Requirements

- Windows 11 or Windows 10
- MinGW-w64 or Visual Studio (for compilation)
- Administrator privileges (for service installation)

## Compilation

### Using MinGW-w64 (GCC)

1. Install MinGW-w64 from: https://www.mingw-w64.org/

2. Open Command Prompt and navigate to the source directory

3. Compile the program:
```bash
gcc -o BatteryMonitorService.exe battery_monitor_service.c -luser32 -ladvapi32 -lpowrprof
```

### Using Visual Studio

1. Open "Developer Command Prompt for VS"

2. Navigate to the source directory

3. Compile:
```cmd
cl battery_monitor_service.c /link user32.lib advapi32.lib powrprof.lib
```

### Using Windows SDK

```cmd
cl /D_WIN32_WINNT=0x0601 battery_monitor_service.c user32.lib advapi32.lib powrprof.lib
```

## Installation as Windows Service

### Step 1: Create Service Directory

1. Create a directory for the service:
```cmd
mkdir C:\BatteryMonitor
```

2. Copy the compiled executable:
```cmd
copy BatteryMonitorService.exe C:\BatteryMonitor\
```

### Step 2: Install the Service

Open Command Prompt **as Administrator** and run:

```cmd
sc.exe create BatteryMonitorService binPath= "C:\BatteryMonitor\BatteryMonitorService.exe" DisplayName= "Battery Monitor Service" start= auto
```

**Note:** There must be a space after the equals sign in sc.exe commands!

### Step 3: Configure Service Description (Optional)

```cmd
sc.exe description BatteryMonitorService "Monitors battery status and alerts on low/full battery"
```

### Step 4: Start the Service

```cmd
sc.exe start BatteryMonitorService
```

### Step 5: Verify Service is Running

```cmd
sc.exe query BatteryMonitorService
```

Or open Services Manager:
```cmd
services.msc
```

Look for "Battery Monitor Service" in the list.

## Service Management Commands

### Check Service Status
```cmd
sc.exe query BatteryMonitorService
```

### Start Service
```cmd
sc.exe start BatteryMonitorService
```

### Stop Service
```cmd
sc.exe stop BatteryMonitorService
```

### Restart Service
```cmd
sc.exe stop BatteryMonitorService
sc.exe start BatteryMonitorService
```

### Delete Service
```cmd
sc.exe stop BatteryMonitorService
sc.exe delete BatteryMonitorService
```

### Set Service to Start Automatically
```cmd
sc.exe config BatteryMonitorService start= auto
```

### Set Service to Start Manually
```cmd
sc.exe config BatteryMonitorService start= demand
```

## Configuration

### Battery Thresholds

You can modify the thresholds in the source code before compilation:

```c
#define LOW_BATTERY_THRESHOLD 20        // Alert when battery < 20%
#define CRITICAL_BATTERY_THRESHOLD 5    // Critical alert when < 5%
#define FULL_BATTERY_THRESHOLD 100      // Alert when fully charged
```

### Log File Location

By default, logs are written to:
```
C:\BatteryMonitor\battery_log.txt
```

You can change this in the source code:
```c
#define LOG_FILE "C:\\BatteryMonitor\\battery_log.txt"
```

## Viewing Logs

To view the service logs:

```cmd
notepad C:\BatteryMonitor\battery_log.txt
```

Or use PowerShell:
```powershell
Get-Content C:\BatteryMonitor\battery_log.txt -Tail 50
```

## Troubleshooting

### Service Fails to Start

1. Check if the executable path is correct:
```cmd
sc.exe qc BatteryMonitorService
```

2. Verify the executable exists:
```cmd
dir C:\BatteryMonitor\BatteryMonitorService.exe
```

3. Check Windows Event Viewer for errors:
   - Open Event Viewer (eventvwr.msc)
   - Navigate to: Windows Logs → Application
   - Look for errors from "BatteryMonitorService"

### Service Stops Unexpectedly

1. Check the log file for errors:
```cmd
type C:\BatteryMonitor\battery_log.txt
```

2. Ensure the service has write permissions to the log directory

### No Notifications Appearing

1. Check if notifications are enabled in Windows Settings:
   - Settings → System → Notifications

2. Verify MessageBox calls are not being blocked by system policies

3. Check if the service is running under the correct user account

### Compilation Errors

1. Ensure you have the Windows SDK installed

2. Make sure all required libraries are linked:
   - user32.lib
   - advapi32.lib
   - powrprof.lib

3. Check that you're using a compatible C compiler

## How It Works

### Battery Monitoring

The service uses two methods to monitor battery status:

1. **Polling**: Checks battery status every 30 seconds using `GetSystemPowerStatus()`

2. **Event-based**: Registers for Windows power notifications using:
   - `GUID_ACDC_POWER_SOURCE` - Detects AC/battery power changes
   - `GUID_BATTERY_PERCENTAGE_REMAINING` - Detects battery percentage changes

### Service Architecture

```
Main() → StartServiceCtrlDispatcher()
    ↓
ServiceMain()
    ↓
ServiceWorkerThread()
    ↓
    ├─→ Create Hidden Window
    ├─→ Register Power Notifications
    ├─→ Message Loop (receives WM_POWERBROADCAST)
    └─→ Periodic Battery Check (every 30 seconds)
```

### Notifications

The service monitors and alerts on:

- **Low Battery**: When battery drops below 20% on battery power
- **Critical Battery**: When battery drops below 5% on battery power
- **Full Battery**: When battery reaches 100% while charging
- **Power Source Change**: When AC adapter is plugged/unplugged

## Uninstallation

1. Stop the service:
```cmd
sc.exe stop BatteryMonitorService
```

2. Delete the service:
```cmd
sc.exe delete BatteryMonitorService
```

3. Remove the service files:
```cmd
rmdir /S C:\BatteryMonitor
```

## Advanced Configuration

### Run Service Under Different User Account

```cmd
sc.exe config BatteryMonitorService obj= ".\username" password= "password"
```

### Set Service Recovery Options

Configure what happens if the service fails:

```cmd
sc.exe failure BatteryMonitorService reset= 86400 actions= restart/60000/restart/60000/run/1000
```

This restarts the service after 60 seconds on first and second failure.

### Set Service Dependencies

If you want the service to start after specific services:

```cmd
sc.exe config BatteryMonitorService depend= "Power"
```

## Code Structure

### Main Functions

- `main()` - Entry point, starts service dispatcher
- `ServiceMain()` - Service initialization and main loop
- `ServiceCtrlHandler()` - Handles service control commands (stop, pause, etc.)
- `ServiceWorkerThread()` - Background thread that monitors battery
- `WindowProc()` - Window procedure for receiving power notifications
- `CheckBatteryStatus()` - Checks battery and triggers alerts
- `ShowNotification()` - Displays notification to user
- `WriteToLog()` - Writes log messages to file

### Key Windows APIs Used

- `GetSystemPowerStatus()` - Retrieves battery status
- `RegisterPowerSettingNotification()` - Registers for power events
- `StartServiceCtrlDispatcher()` - Starts the service
- `RegisterServiceCtrlHandler()` - Registers service control handler
- `SetServiceStatus()` - Updates service status
- `CreateWindowEx()` - Creates hidden message-only window
- `MessageBox()` - Shows notifications

## License

This is a demonstration program. Feel free to modify and use as needed.

## Support

For issues or questions:
1. Check the log file: `C:\BatteryMonitor\battery_log.txt`
2. Check Windows Event Viewer
3. Ensure you're running Windows 10 or 11
4. Verify administrator privileges

## Version History

- v1.0 (November 2025) - Initial release
  - Battery monitoring
  - Low/full battery alerts
  - Windows service implementation
  - Power event notifications

## Contributing

Feel free to enhance this service with:
- Toast notifications instead of MessageBox
- Configurable thresholds via config file
- Battery health monitoring
- Battery usage statistics
- Customizable alert sounds
- System tray icon
