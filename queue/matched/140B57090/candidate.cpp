// 0x0000000140B57090  lane 2r-djd1
// The CRT's _vsnprintf: formats an argument list into a buffer of the given count with the legacy termination
// option, and returns -1 on failure.
typedef char* sub_0000000140B57090_Args;

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_0000000140B57090_Args args);   // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

// 0x0000000140B57090
int sub_0000000140B57090(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140B57090_Args args)
{
    int nResult = sub_00000001414F1794(*static_cast<unsigned long long*>(sub_00000001400C5D20()) | 1, pBuffer, nCount, pFormat, nullptr, args);
    return nResult < 0 ? -1 : nResult;
}
