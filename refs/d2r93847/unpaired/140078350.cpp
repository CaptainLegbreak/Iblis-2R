// Steamworks accessor init (steam_api.h): the interface pointer for "SteamFriends017".
// iblis: std:c++17

int sub_000000014125AA20();   // 0x000000014125AA20
void* sub_000000014125AAA0(int hSteamUser, const char* szVersion);   // 0x000000014125AAA0
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000140078350
void sub_0000000140078350(void** ppInterface)
{
    *ppInterface = sub_000000014125AAA0(sub_000000014125AA20(), "SteamFriends017");
}
