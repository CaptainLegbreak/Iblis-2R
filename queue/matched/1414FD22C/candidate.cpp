extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
struct __crt_locale_pointers;
extern "C" int __cdecl _wcsicmp_l(const wchar_t* szLeft, const wchar_t* szRight, __crt_locale_pointers* pLocale);

extern int g_0000000141C77030;   // 0x0000000141C77030
int sub_00000001414FD1EC(const wchar_t* szLeft, const wchar_t* szRight);   // 0x00000001414FD1EC

// 0x00000001414FD22C
int sub_00000001414FD22C(const wchar_t* szLeft, const wchar_t* szRight)
{
    if (!g_0000000141C77030)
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
        return sub_00000001414FD1EC(szLeft, szRight);
    }
    return _wcsicmp_l(szLeft, szRight, nullptr);
}
