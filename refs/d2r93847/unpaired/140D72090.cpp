// Passes whether the option's text is "true" to 0x140D7CE30.

int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
void sub_0000000140D7CE30(bool bValue);   // 0x0000000140D7CE30

// 0x0000000140D72090
void sub_0000000140D72090(const char** pszValue)
{
    sub_0000000140D7CE30(sub_00000001412277D0(*pszValue, "true") == 0);
}
