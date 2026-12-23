struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D5B60();   // 0x00000001415D5B60
extern char g_0000000141EAB080[];   // 0x0000000141EAB080
extern char g_0000000141EAB0A8[];   // 0x0000000141EAB0A8
extern char g_0000000141EAB0D0[];   // 0x0000000141EAB0D0
extern char g_0000000141EAB0F8[];   // 0x0000000141EAB0F8
extern char g_0000000141EAB120[];   // 0x0000000141EAB120

// Static initializer: the five options panel names ("SoundOptionsPanel", "VideoOptionsPanel", "GameplayOptionsPanel",
// "OnlineGameOptionsPanel", "KeyBindingMenu"), then registers their destructor.
// 0x0000000140054500
void sub_0000000140054500()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141EAB080, "SoundOptionsPanel", 0x11);
    sub_000000014005CDA0((String_140035890*)g_0000000141EAB0A8, "VideoOptionsPanel", 0x11);
    sub_000000014005CDA0((String_140035890*)g_0000000141EAB0D0, "GameplayOptionsPanel", 0x14);
    sub_000000014005CDA0((String_140035890*)g_0000000141EAB0F8, "OnlineGameOptionsPanel", 0x16);
    sub_000000014005CDA0((String_140035890*)g_0000000141EAB120, "KeyBindingMenu", 0xe);
    atexit(sub_00000001415D5B60);
}
