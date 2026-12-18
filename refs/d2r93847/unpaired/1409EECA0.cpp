// Logs "TSessions::HasSessionUpdate" on the "PlatformServices" channel (level 1) and returns false: a platform service this build does not
// implement. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001409EECA0
bool sub_00000001409EECA0()
{
    sub_000000014123B050_Log("PlatformServices", 1, "Fog\\src\\platform\\desktop_steam\\PlatformServicesDesktopSteam.cpp", 1041, "TSessions::HasSessionUpdate");
    return false;
}
