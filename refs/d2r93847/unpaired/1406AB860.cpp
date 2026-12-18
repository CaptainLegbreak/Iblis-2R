int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
void sub_0000000140A189D0(void* pObject, bool bValue);   // 0x0000000140A189D0
// iblis: differs this caller passes a second argument (a bool) to 0x140A189D0
extern void* g_0000000143414EE8;   // 0x0000000143414EE8

// 0x00000001406AB860
void sub_00000001406AB860(const char** pszValue)
{
    int nCompare = sub_00000001412277D0(*pszValue, "true");
    sub_0000000140A189D0(g_0000000143414EE8, nCompare == 0);
}
