typedef unsigned long long size_t;
typedef struct __crt_locale_pointers* _locale_t;

extern "C" int __cdecl _mbstowcs_s_l(size_t* pnConverted, wchar_t* wszDest, size_t nDestSize, const char* szSource, size_t nCount, _locale_t pLocale);

// 0x00000001414F7FD8
extern "C" int __cdecl sub_00000001414F7FD8(size_t* pnConverted, wchar_t* wszDest, size_t nDestSize, const char* szSource, size_t nCount)
{
    return _mbstowcs_s_l(pnConverted, wszDest, nDestSize, szSource, nCount, nullptr);
}
