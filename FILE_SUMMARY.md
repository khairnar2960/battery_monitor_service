# Battery Monitor Service - File Summary

## Source Files

1. **battery_monitor_service.c** - Main service implementation (11.6 KB)
   - Full Windows service with power event monitoring
   - Low/full battery alerts
   - Background service mode

2. **battery_monitor_console.c** - Console test version (8.7 KB)
   - Same monitoring functionality
   - Runs in console window for testing
   - Easier to debug

## Documentation

3. **README.md** - Complete documentation (8.2 KB)
   - Detailed compilation instructions
   - Service installation steps
   - Configuration options
   - Troubleshooting guide

4. **QUICK_START.md** - Quick reference
   - Fast setup guide
   - Common commands
   - Basic troubleshooting

## Batch Files (Windows)

5. **compile.bat** - Compile the service version
6. **compile_console.bat** - Compile the console test version
7. **install_service.bat** - Install as Windows service (requires admin)
8. **uninstall_service.bat** - Remove the service (requires admin)
9. **start_service.bat** - Start the service (requires admin)
10. **stop_service.bat** - Stop the service (requires admin)
11. **check_status.bat** - View service status and logs

## Usage Workflow

### Option 1: Test First (Recommended)
```
1. compile_console.bat
2. Run BatteryMonitorConsole.exe
3. Test functionality
4. compile.bat
5. install_service.bat (as admin)
```

### Option 2: Direct Installation
```
1. compile.bat
2. install_service.bat (as admin)
```

## Key Features

✅ Battery percentage monitoring
✅ Charging status detection
✅ Low battery alerts (< 20%)
✅ Critical battery alerts (< 5%)
✅ Full battery alerts (100%)
✅ AC power change detection
✅ Background service mode
✅ Automatic Windows startup
✅ Detailed logging
✅ Event-based notifications

## System Requirements

- Windows 11 or Windows 10
- MinGW-w64 or Visual Studio (for compilation)
- Administrator privileges (for service installation)

## Compilation Requirements

Libraries needed:
- user32.lib (Windows API)
- advapi32.lib (Service Control Manager)
- powrprof.lib (Power management)

## File Sizes

Total package size: ~30 KB of source code
Compiled executable: ~50-100 KB (depending on compiler)

## Notes

- Service logs to: C:\BatteryMonitor\battery_log.txt
- Service binary: C:\BatteryMonitor\BatteryMonitorService.exe
- All batch files must be run from the same directory as source files
- Installation batch files require Administrator privileges
- Console test version does NOT require admin privileges
