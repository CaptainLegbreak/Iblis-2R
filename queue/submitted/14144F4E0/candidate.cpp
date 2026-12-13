typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)

extern "C" int __cdecl common_vsprintf_s(unsigned __int64 nOptions, char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);   // 0x000000014157A6F8
void* sub_000000014005F3D0();   // 0x000000014005F3D0

inline int VSPrintfS_14144F4E0(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs)
{
    int nResult = common_vsprintf_s(*(unsigned __int64*)sub_000000014005F3D0(), pBuffer, nBufferCount, szFormat, pLocale, pArgs);
    return nResult < 0 ? -1 : nResult;
}

// 0x000000014144F4E0
int sub_000000014144F4E0(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    int nResult = VSPrintfS_14144F4E0(pBuffer, nBufferCount, szFormat, nullptr, pArgs);
    return nResult;
}
