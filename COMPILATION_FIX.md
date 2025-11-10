# Compilation Fix - GUID Linking Error

## Problem

When compiling the battery monitor program, you encountered this error:

```
undefined reference to `GUID_BATTERY_PERCENTAGE_REMAINING'
undefined reference to `GUID_ACDC_POWER_SOURCE'
```

This is a common issue when working with GUIDs in Windows C programs.

## Root Cause

The GUIDs need to be **initialized** (defined), not just **declared**. By default, when you use `DEFINE_GUID()` in a header, it only declares the GUID as external. To actually instantiate the GUID in your compilation unit, you must define `INITGUID` **before** including the header files that contain the GUID definitions.

## Solution

Both files have been **automatically fixed**. The key changes are:

### 1. Add INITGUID Definition

Add this line **BEFORE** any Windows includes:

```c
#define INITGUID  // Must be defined BEFORE including headers
#include <windows.h>
#include <guiddef.h>
```

### 2. Include guiddef.h

Make sure to include the GUID definition header:

```c
#include <guiddef.h>
```

### 3. Keep DEFINE_GUID Lines

The GUID definitions remain the same:

```c
DEFINE_GUID(GUID_ACDC_POWER_SOURCE, 0x5D3E9A59, 0xE9D5, 0x4B00, 0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48);
DEFINE_GUID(GUID_BATTERY_PERCENTAGE_REMAINING, 0xA7AD8041, 0xB45A, 0x4CAE, 0x87, 0xA3, 0xEE, 0xCB, 0xB4, 0x68, 0xA9, 0xE1);
```

## Compilation Command

Now use this command to compile:

### Console Test Version

```bash
cc -o BatteryMonitorConsole.exe battery_monitor_console.c -luser32 -ladvapi32 -lpowrprof
```

### Service Version

```bash
cc -o BatteryMonitorService.exe battery_monitor_service.c -luser32 -ladvapi32 -lpowrprof
```

Or with explicit flags:

```bash
gcc -o BatteryMonitorConsole.exe battery_monitor_console.c -luser32 -ladvapi32 -lpowrprof -Wall -Wextra
```

## Why This Works

- `INITGUID` tells the compiler to **instantiate** the GUIDs (create actual storage for them)
- Without `INITGUID`, the GUIDs are only declared as external symbols
- The linker cannot find these external symbols, resulting in "undefined reference" errors
- `guiddef.h` contains the proper GUID macro definitions

## Verification

After compilation, you should see:

```
✅ Compilation successful!
```

No linking errors should appear.

## Updated Files

Both source files have been updated with the fix:

- ✅ `battery_monitor_console.c` - Console test version (FIXED)
- ✅ `battery_monitor_service.c` - Windows service version (FIXED)

## Quick Test

To verify the console version works:

```bash
BatteryMonitorConsole.exe
```

You should see:

```
========================================
Battery Monitor - Console Test Version
========================================
Press Ctrl+C to exit

✅ Power notifications registered successfully!
Monitoring battery events...

========================================
Battery Status Information
========================================
Power Source: AC Power
Battery State: Charging
Battery Percentage: 85%
...
```

## Troubleshooting

### Still Getting Errors?

**Error: `INITGUID` not recognized**
- Solution: Make sure `INITGUID` is defined **before** any `#include` statements

**Error: `guiddef.h` not found**
- Solution: This header is part of the Windows SDK, should be included with MinGW
- Update your MinGW installation

**Error: Still undefined references**
- Make sure you're using the **updated files**
- Delete old object files: `rm *.o`
- Recompile from scratch

### Different Compiler?

**Using Visual Studio:**
```cmd
cl battery_monitor_console.c /link user32.lib advapi32.lib powrprof.lib
```

**Using MinGW-w64:**
```bash
x86_64-w64-mingw32-gcc -o BatteryMonitorConsole.exe battery_monitor_console.c -luser32 -ladvapi32 -lpowrprof
```

## Why This Happened

The Windows API defines many GUIDs in headers, but they're only declared by default. The `INITGUID` preprocessor directive tells the compiler to actually create storage for these GUIDs in your object file. Without it, you get linking errors because the symbols exist nowhere.

This is a common pattern in Windows programming when using power management, device notifications, and COM interfaces.

## Reference

- Microsoft Docs: [DEFINE_GUID macro](https://docs.microsoft.com/en-us/previous-versions/windows/desktop/legacy/ms683937(v=vs.85))
- Windows SDK: Power Settings GUIDs documentation

## Next Steps

1. Verify compilation with: `BatteryMonitorConsole.exe`
2. Test battery monitoring in console mode
3. Install service version: `install_service.bat` (as Administrator)
4. Verify service runs: `check_status.bat`
