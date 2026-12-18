// From Iblis-Codex's InternalVPrintf (Storm). D2R's CRT is the UCRT, whose _vsnprintf and vsprintf
// are inline wrappers around __stdio_common_vsprintf; they are written out here as the UCRT has them.
typedef char* va_list;

extern "C" unsigned long long* __local_stdio_printf_options();   // 0x0000000140083930
extern "C" int __stdio_common_vsprintf(unsigned long long nOptions, char* szBuffer, unsigned long long nBufferCount, const char* szFormat, void* pLocale, va_list args);   // 0x00000001412DE650

__forceinline int UCRT_vsnprintf(char* szBuffer, unsigned long long nBufferCount, const char* szFormat, va_list args)
{
    const int nResult = __stdio_common_vsprintf(*__local_stdio_printf_options() | 1, szBuffer, nBufferCount, szFormat, nullptr, args);
    return nResult < 0 ? -1 : nResult;
}

inline int UCRT_vsprintf(char* szBuffer, const char* szFormat, va_list args)
{
    return UCRT_vsnprintf(szBuffer, (unsigned long long)-1, szFormat, args);
}

// 0x000000014123D8F0
unsigned long long InternalVPrintf(char* szDest, unsigned long long nSize, const char* szFormat, va_list args)
{
    if (nSize)
    {
        if (nSize != 0x7FFFFFFF)
        {
            unsigned long long nResult = UCRT_vsnprintf(szDest, nSize, szFormat, args);
            if (nResult >= nSize)
            {
                nResult = nSize - 1;
                szDest[nResult] = 0;
            }
            return nResult;
        }
        return UCRT_vsprintf(szDest, szFormat, args);
    }
    return 0;
}
