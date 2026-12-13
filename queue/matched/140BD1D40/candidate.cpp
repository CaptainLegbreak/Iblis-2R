// 0x0000000140BD1D40  lane 2r-djd1
// The CRT's _vsnprintf: formats an argument list into a buffer of the given count with the legacy termination
// option, and returns -1 on failure.
typedef char* sub_0000000140BD1D40_Args;

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_0000000140BD1D40_Args args);   // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

// 0x0000000140BD1D40
int sub_0000000140BD1D40(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD1D40_Args args)
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 1, pBuffer, nCount, pFormat, nullptr, args);
    return nResult < 0 ? -1 : nResult;
}
