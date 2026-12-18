// PlatformServicesDesktopSteam.cpp: 2 when the Steam context at 0x142291170 resolves to an interface, else 0.

void** sub_000000014125AA80(void* pContext);   // 0x000000014125AA80
extern char g_0000000142291170;   // 0x0000000142291170

// 0x00000001409EDDB0
int sub_00000001409EDDB0()
{
    return *sub_000000014125AA80(&g_0000000142291170) ? 2 : 0;
}
