// iblis: std:c++17
#include <windows.h>

// A monitor's current display mode.
struct DisplayMode_140B3B720
{
    HMONITOR hMonitor;                  // 0x00
    unsigned int nWidth;                // 0x08
    unsigned int nHeight;               // 0x0C
    unsigned int nBitsPerPixel;         // 0x10
    unsigned int nRefreshRate;          // 0x14
};

// A monitor; the object pointer is the monitor handle itself.
struct Monitor_140B3B720
{
    DisplayMode_140B3B720 GetDisplayMode();   // 0x0000000140B3B720
};

extern HWND g_0000000141E37328;   // 0x0000000141E37328

// What the device is given to resize its swap chain.
struct SwapChainDesc_14086C3A0
{
    HWND hWindow;                       // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    int nWidth;                         // 0x18
    int nHeight;                        // 0x1C
    int n20;                            // 0x20
    unsigned short n24;                 // 0x24
    int n28;                            // 0x28
    int nMode;                          // 0x2C
    int n30;                            // 0x30
    bool b34;                           // 0x34
};

struct Device_14086C3A0;
typedef void (*ResizeFn_14086C3A0)(Device_14086C3A0* pThis, RECT* pRect, void* pTarget, SwapChainDesc_14086C3A0* pDesc);
struct Device_14086C3A0
{
    void** pVtbl;
};

struct Display_14086C3A0
{
    char aUnknown00[0x10];
    Device_14086C3A0* pDevice;          // 0x10
    void* p18;                          // 0x18
    char aUnknown20[0x40];
    void* p60;                          // 0x60
    char aUnknown68[0x20];
    unsigned short n88;                 // 0x88
    int nMode;                          // 0x8C
    int n90;                            // 0x90
    unsigned int nRefreshRate;          // 0x94
};

// Switches the display mode: resizes the device to the window's client area, then reads the refresh rate of the
// monitor the window is on.
// 0x000000014086C3A0
void sub_000000014086C3A0(Display_14086C3A0* pDisplay, int nMode)
{
    pDisplay->nMode = nMode;
    SwapChainDesc_14086C3A0 tDesc;
    tDesc.p08 = 0;
    tDesc.n20 = 0;
    tDesc.b34 = false;
    tDesc.p10 = pDisplay->p18;
    tDesc.n28 = pDisplay->n90;
    tDesc.n24 = pDisplay->n88;
    tDesc.nMode = nMode;
    tDesc.n30 = 0x1C;
    tDesc.hWindow = g_0000000141E37328;
    RECT tRect;
    GetClientRect(g_0000000141E37328, &tRect);
    tDesc.nWidth = tRect.right - tRect.left;
    tDesc.nHeight = tRect.bottom - tRect.top;
    ((ResizeFn_14086C3A0)pDisplay->pDevice->pVtbl[0x328 / 8])(pDisplay->pDevice, &tRect, pDisplay->p60, &tDesc);
    HMONITOR hMonitor = MonitorFromWindow(g_0000000141E37328, MONITOR_DEFAULTTONULL);
    pDisplay->nRefreshRate = reinterpret_cast<Monitor_140B3B720*>(hMonitor)->GetDisplayMode().nRefreshRate;
}
