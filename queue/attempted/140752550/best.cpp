#include <cstring>
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath); // 0x0000000140B4CA00
extern char g_0000000141E0ABC0[]; // 0x141E0ABC0
struct StringView_140752550
{
    const char* pData;
    unsigned long long nSize;
    StringView_140752550(const char* p) : pData(p), nSize(Length(p)) {}
    static unsigned long long Length(const char* p)
    {
        if (!*p)
            return 0;
        return strlen(p);
    }
};
struct Locale_140A9FCA0;
Locale_140A9FCA0* sub_0000000140A9FCA0(StringView_140752550* pName); // 0x140A9FCA0

// 0x140752550
Locale_140A9FCA0* sub_0000000140752550(const char* szName)
{
    char aPath[0x104];
    sub_0000000140B4CA00(aPath, sizeof(aPath), "locales", g_0000000141E0ABC0);
    sub_0000000140B4CA00(aPath, sizeof(aPath), aPath, szName);
    StringView_140752550 tName = aPath;
    Locale_140A9FCA0* pLocale = sub_0000000140A9FCA0(&tName);
    if (!pLocale) {
        tName = szName;
        pLocale = sub_0000000140A9FCA0(&tName);
    }
    return pLocale;
}
