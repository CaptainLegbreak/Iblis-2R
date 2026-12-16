typedef char* sub_0000000140BD2030_Args;

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_0000000140BD2030_Args args);   // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them
int sub_0000000140BD1D40(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD1D40

// The CRT's inline _vsprintf_l: an unbounded format with the legacy termination option.
inline int sub_0000000140BD2030_Format(char* pBuffer, const char* pFormat, void* pLocale, sub_0000000140BD2030_Args args)
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 1, pBuffer, (unsigned long long)-1, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

// Formats an argument list into a buffer of nCount characters, truncating and terminating it; 0x7FFFFFFF means
// unbounded. Returns the length written.
// 0x0000000140BD2030
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args)
{
    if (nCount)
    {
        if (nCount != 0x7FFFFFFF)
        {
            long long nResult = sub_0000000140BD1D40(pBuffer, nCount, pFormat, args);
            if ((unsigned long long)nResult >= nCount)
            {
                nResult = nCount - 1;
                pBuffer[nResult] = 0;
            }
            return nResult;
        }
        return sub_0000000140BD2030_Format(pBuffer, pFormat, nullptr, args);
    }
    return 0;
}
