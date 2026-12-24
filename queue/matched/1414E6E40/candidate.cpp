extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
struct __crt_locale_pointers;
extern "C" int __cdecl _stricmp_l(const char* szLeft, const char* szRight, __crt_locale_pointers* pLocale);

extern int g_0000000141C77030;   // 0x0000000141C77030
int sub_00000001414E6E04(const char* szLeft, const char* szRight);   // 0x00000001414E6E04

// 0x00000001414E6E40
int sub_00000001414E6E40(const char* szLeft, const char* szRight)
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
        return sub_00000001414E6E04(szLeft, szRight);
    }
    return _stricmp_l(szLeft, szRight, nullptr);
}
