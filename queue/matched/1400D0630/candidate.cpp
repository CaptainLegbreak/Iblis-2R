typedef char* sub_00000001400C5D30_Args;
extern "C" void __cdecl __va_start(sub_00000001400C5D30_Args* pArgs, ...);

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400C5D30_Args args);   // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

inline int sub_00000001400D0630_Format(char* pBuffer, const char* pFormat, void* pLocale, sub_00000001400C5D30_Args args)
{
    int nResult = sub_00000001414F1794(*static_cast<unsigned long long*>(sub_00000001400C5D20()) | 1, pBuffer, static_cast<unsigned long long>(-1), pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

// Formats into an unbounded buffer, returning -1 on failure.
// 0x00000001400D0630
int sub_00000001400D0630(char* pBuffer, const char* pFormat, ...)
{
    int nResult;
    sub_00000001400C5D30_Args args;
    __va_start(&args, pFormat);
    nResult = sub_00000001400D0630_Format(pBuffer, pFormat, nullptr, args);
    return nResult;
}
