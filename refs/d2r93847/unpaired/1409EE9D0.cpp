// Logs "Sessions::GetSessionJoinRestriction" on the "PlatformServices" channel (level 1) and returns true: a platform service this build does not
// implement. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001409EE9D0
bool sub_00000001409EE9D0()
{
    sub_000000014123B050_Log("PlatformServices", 1, "Fog\\src\\platform\\desktop_steam\\PlatformServicesDesktopSteam.cpp", 1004, "Sessions::GetSessionJoinRestriction");
    return true;
}
