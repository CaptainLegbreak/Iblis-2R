struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141547300();   // 0x0000000141547300
extern String_1400357E0 g_0000000141DBBCA0;   // 0x0000000141DBBCA0
extern String_1400357E0 g_0000000141DBBCC8;   // 0x0000000141DBBCC8
extern String_1400357E0 g_0000000141DBBCF0;   // 0x0000000141DBBCF0
extern String_1400357E0 g_0000000141DBBD18;   // 0x0000000141DBBD18
extern String_1400357E0 g_0000000141DBBD40;   // 0x0000000141DBBD40

// Static initializer: the five options panel names ("SoundOptionsPanel", "VideoOptionsPanel", "GameplayOptionsPanel",
// "OnlineGameOptionsPanel", "KeyBindingMenu"), then registers their destructor.
// 0x0000000140054400
void sub_0000000140054400()
{
    sub_000000014005CDB0(&g_0000000141DBBCA0, "SoundOptionsPanel", 0x11);
    sub_000000014005CDB0(&g_0000000141DBBCC8, "VideoOptionsPanel", 0x11);
    sub_000000014005CDB0(&g_0000000141DBBCF0, "GameplayOptionsPanel", 0x14);
    sub_000000014005CDB0(&g_0000000141DBBD18, "OnlineGameOptionsPanel", 0x16);
    sub_000000014005CDB0(&g_0000000141DBBD40, "KeyBindingMenu", 0xe);
    atexit(sub_0000000141547300);
}
