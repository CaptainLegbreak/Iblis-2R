#include <cstring>
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath); // 0x0000000140BC6E70
extern char g_0000000141EF9E30[]; // 0x141EF9E30
struct StringView_1407C3120
{
    const char* pData;
    unsigned long long nSize;
    StringView_1407C3120(const char* p) : pData(p), nSize(Length(p)) {}
    static unsigned long long Length(const char* p)
    {
        if (!*p)
            return 0;
        return strlen(p);
    }
};
struct Locale_140B19B40;
Locale_140B19B40* sub_0000000140B19B40(StringView_1407C3120* pName); // 0x140B19B40

// 0x1407C3120
Locale_140B19B40* sub_00000001407C3120(const char* szName)
{
    char aPath[0x104];
    sub_0000000140BC6E70(aPath, sizeof(aPath), "locales", g_0000000141EF9E30);
    sub_0000000140BC6E70(aPath, sizeof(aPath), aPath, szName);
    StringView_1407C3120 tName = aPath;
    Locale_140B19B40* pLocale = sub_0000000140B19B40(&tName);
    if (!pLocale) {
        tName = szName;
        pLocale = sub_0000000140B19B40(&tName);
    }
    return pLocale;
}
