// 0x00000001401663B0  looks up the title string of the open item-service panel

#include <cstring>

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};


extern int g_0000000141DEBE60;              // 0x0000000141DEBE60
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

inline unsigned long long Length_1401663B0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

// 0x00000001401663B0
void* sub_00000001401663B0()
{
    const char* pszName = "Upgrade";
    if (!g_0000000141DEBE60)
        pszName = "OrificePanelTitle";
    else if (g_0000000141DEBCF4 == 0x1FF)
        pszName = "Addsocketsui";
    else if (g_0000000141DEBCF4 == 0x200)
        pszName = "Personalizeui";
    StringView_1401A9400 tName = { pszName, Length_1401663B0(pszName) };
    return sub_0000000140477D70(&tName);
}
