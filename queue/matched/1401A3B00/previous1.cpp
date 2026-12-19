// 0x00000001401A3B00  looks up the title string of the open item-service panel

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

extern int g_0000000141EDB0C8;              // 0x0000000141EDB0C8
extern unsigned short g_0000000141EDAF64;   // 0x0000000141EDAF64
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

inline unsigned long long Length_1401A3B00(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

// 0x00000001401A3B00
void* sub_00000001401A3B00()
{
    const char* pszName = "Upgrade";
    if (!g_0000000141EDB0C8)
        pszName = "OrificePanelTitle";
    else if (g_0000000141EDAF64 == 0x1FF)
        pszName = "Addsocketsui";
    else if (g_0000000141EDAF64 == 0x200)
        pszName = "Personalizeui";
    StringView_1401EB9D0 tName = { pszName, Length_1401A3B00(pszName) };
    return sub_00000001404C3C50(&tName);
}
