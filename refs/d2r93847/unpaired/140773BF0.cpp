// Sets the flag at 0x14341D428 when the option's text is "true".

int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
extern bool g_000000014341D428;   // 0x000000014341D428

// 0x0000000140773BF0
void sub_0000000140773BF0(const char** pszValue)
{
    g_000000014341D428 = sub_00000001412277D0(*pszValue, "true") == 0;
}
