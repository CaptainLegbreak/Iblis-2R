typedef char* va_list_140ABA270;
extern "C" void __cdecl __va_start(va_list_140ABA270*, ...);
void* sub_0000000141586838(unsigned int nIndex);   // 0x0000000141586838
void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A48C(unsigned long long nOptions, void* pStream, const char* szFormat, void* pLocale, va_list_140ABA270 args);   // 0x000000014157A48C

__forceinline int Vfprintf_140ABA270(void* pStream, const char* szFormat, void* pLocale, va_list_140ABA270 args)
{
    return sub_000000014157A48C(*(unsigned long long*)sub_000000014005F3D0(), pStream, szFormat, pLocale, args);
}

// 0x0000000140ABA270
int sub_0000000140ABA270(const char* const szFormat, ...)
{
    va_list_140ABA270 args;
    __va_start(&args, szFormat);
    int nResult = Vfprintf_140ABA270(sub_0000000141586838(1), szFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
