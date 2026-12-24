typedef char* sub_00000001400C5D30_Args;
extern "C" void __cdecl __va_start(sub_00000001400C5D30_Args* pArgs, ...);

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400C5D30_Args args);   // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

inline int sub_00000001400C5D30_Format(char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400C5D30_Args args)
{
    int nResult = sub_00000001414F1794(*static_cast<unsigned long long*>(sub_00000001400C5D20()) | 2, pBuffer, nCount, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

// Formats into a buffer of the given size, returning -1 on failure.
// 0x00000001400C5D30
int sub_00000001400C5D30(char* pBuffer, unsigned long long nCount, const char* pFormat, ...)
{
    int nResult;
    sub_00000001400C5D30_Args args;
    __va_start(&args, pFormat);
    nResult = sub_00000001400C5D30_Format(pBuffer, nCount, pFormat, nullptr, args);
    return nResult;
}
