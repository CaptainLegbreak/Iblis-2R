typedef char* sub_00000001400DD530_Args;
extern "C" void __cdecl __va_start(sub_00000001400DD530_Args* pArgs, ...);

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400DD530_Args args);   // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

inline int sub_00000001400E7D40_Format(char* pBuffer, const char* pFormat, void* pLocale, sub_00000001400DD530_Args args)
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 1, pBuffer, static_cast<unsigned long long>(-1), pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

// Formats into an unbounded buffer, returning -1 on failure.
// 0x00000001400E7D40
int sub_00000001400E7D40(char* pBuffer, const char* pFormat, ...)
{
    int nResult;
    sub_00000001400DD530_Args args;
    __va_start(&args, pFormat);
    nResult = sub_00000001400E7D40_Format(pBuffer, pFormat, nullptr, args);
    return nResult;
}
