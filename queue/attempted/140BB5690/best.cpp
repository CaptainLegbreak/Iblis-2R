// iblis: std:c++17
#include <windows.h>
#include <cstring>

// A monitor's current display mode.
struct DisplayMode_140BB5690
{
    HMONITOR hMonitor;                  // 0x00
    unsigned int nWidth;                // 0x08
    unsigned int nHeight;               // 0x0C
    unsigned int nBitsPerPixel;         // 0x10
    unsigned int nRefreshRate;          // 0x14
};

// A monitor; the object pointer is the monitor handle itself.
struct Monitor_140BB5690
{
    DisplayMode_140BB5690 GetDisplayMode();
};

// Reads the monitor's device name and current display settings; all zero when either query fails.
// 0x0000000140BB5690
DisplayMode_140BB5690 Monitor_140BB5690::GetDisplayMode()
{
    HMONITOR hMonitor = reinterpret_cast<HMONITOR>(this);
    MONITORINFOEXW tInfo = {};
    tInfo.cbSize = sizeof(tInfo);
    if (GetMonitorInfoW(hMonitor, &tInfo))
    {
        DEVMODEW tMode;
        memset(&tMode, 0, sizeof(tMode));
        tMode.dmSize = sizeof(tMode);
        if (EnumDisplaySettingsW(tInfo.szDevice, ENUM_CURRENT_SETTINGS, &tMode))
        {
            DisplayMode_140BB5690 tResult;
            tResult.hMonitor = hMonitor;
            tResult.nWidth = tMode.dmPelsWidth;
            tResult.nHeight = tMode.dmPelsHeight;
            tResult.nBitsPerPixel = tMode.dmBitsPerPel;
            tResult.nRefreshRate = tMode.dmDisplayFrequency;
            return tResult;
        }
    }
    DisplayMode_140BB5690 tEmpty = {};
    return tEmpty;
}
