typedef unsigned long long size_t;

extern "C" int __cdecl _strnicoll_l(const char* szString1, const char* szString2, size_t nCount, struct __crt_locale_pointers* pLocale);
int sub_000000014157A8FC(const char* szString1, const char* szString2, size_t nCount);   // 0x000000014157A8FC

extern int g_0000000141D66230;   // 0x0000000141D66230

// 0x000000014159DB68
int sub_000000014159DB68(const char* szString1, const char* szString2, size_t nCount)
{
    if (!g_0000000141D66230)
    {
        return sub_000000014157A8FC(szString1, szString2, nCount);
    }

    return _strnicoll_l(szString1, szString2, nCount, nullptr);
}
