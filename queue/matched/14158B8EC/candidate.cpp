extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
struct __crt_locale_pointers;
extern "C" int __cdecl _wcsicmp_l(const wchar_t* szLeft, const wchar_t* szRight, __crt_locale_pointers* pLocale);

extern int g_0000000141D66230;   // 0x0000000141D66230
int sub_000000014158B8AC(const wchar_t* szLeft, const wchar_t* szRight);   // 0x000000014158B8AC

// 0x000000014158B8EC
int sub_000000014158B8EC(const wchar_t* szLeft, const wchar_t* szRight)
{
    if (!g_0000000141D66230)
    {
        if (!szLeft)
        {
            *_errno() = 22;
            _invalid_parameter_noinfo();
            return 0x7FFFFFFF;
        }
        if (!szRight)
        {
            *_errno() = 22;
            _invalid_parameter_noinfo();
            return 0x7FFFFFFF;
        }
        return sub_000000014158B8AC(szLeft, szRight);
    }
    return _wcsicmp_l(szLeft, szRight, nullptr);
}
