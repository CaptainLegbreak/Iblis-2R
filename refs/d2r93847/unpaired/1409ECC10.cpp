// Logs "Utility::CacheGamertagForPlatformId" on the "PlatformServices" channel (level 1) with its source position. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001409ECC10
void sub_00000001409ECC10()
{
    sub_000000014123B050_Log("PlatformServices", 1, "Fog\\src\\platform\\desktop_steam\\PlatformServicesDesktopSteam.cpp", 1146, "Utility::CacheGamertagForPlatformId");
}
