// PlatformServicesDesktopSteam.cpp: looks up the "SteamUtils010" interface and stores it in *ppInterface.

void* sub_000000014125AAA0(void* hSteamUser, const char* szVersion);   // 0x000000014125AAA0

// 0x00000001409F00A0
void sub_00000001409F00A0(void** ppInterface)
{
    *ppInterface = sub_000000014125AAA0(nullptr, "SteamUtils010");
}
