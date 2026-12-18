// Sets the flag at 0x142A2CFD0 when the option's text is "true".

int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
extern bool g_0000000142A2CFD0;   // 0x0000000142A2CFD0

// 0x00000001400D8AD0
void sub_00000001400D8AD0(const char** pszValue)
{
    g_0000000142A2CFD0 = sub_00000001412277D0(*pszValue, "true") == 0;
}
