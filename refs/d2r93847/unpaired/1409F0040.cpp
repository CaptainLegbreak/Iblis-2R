// Steamworks accessor init (steam_api.h): the interface pointer for "STEAMAPPS_INTERFACE_VERSION008".
// iblis: std:c++17

int sub_000000014125AA20();   // 0x000000014125AA20
void* sub_000000014125AAA0(int hSteamUser, const char* szVersion);   // 0x000000014125AAA0
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x00000001409F0040
void sub_00000001409F0040(void** ppInterface)
{
    *ppInterface = sub_000000014125AAA0(sub_000000014125AA20(), "STEAMAPPS_INTERFACE_VERSION008");
}
