typedef unsigned long long size_t;

extern "C" int __cdecl _strnicoll_l(const char* szString1, const char* szString2, size_t nCount, struct __crt_locale_pointers* pLocale);
int sub_00000001414E8050(const char* szString1, const char* szString2, size_t nCount);   // 0x00000001414E8050

extern int g_0000000141C77030;   // 0x0000000141C77030

// 0x000000014150F4A8
int sub_000000014150F4A8(const char* szString1, const char* szString2, size_t nCount)
{
    if (!g_0000000141C77030)
    {
        return sub_00000001414E8050(szString1, szString2, nCount);
    }

    return _strnicoll_l(szString1, szString2, nCount, nullptr);
}
