typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)

extern "C" int __cdecl common_vsprintf_s(unsigned __int64 nOptions, char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);   // 0x000000014157A6F8
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_000000014005F3D0();   // 0x000000014005F3D0

inline int _vsprintf_s_l_140BD7500(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs)
{
    int nResult = common_vsprintf_s(*(unsigned __int64*)sub_000000014005F3D0(), pBuffer, nBufferCount, szFormat, pLocale, pArgs);
    return nResult < 0 ? -1 : nResult;
}

inline int vsprintf_s_140BD7500(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, va_list pArgs)
{
    return _vsprintf_s_l_140BD7500(pBuffer, nBufferCount, szFormat, nullptr, pArgs);
}

// 0x0000000140BD7500
int sub_0000000140BD7500(char* pBuffer, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    int nResult = vsprintf_s_140BD7500(pBuffer, 10, szFormat, pArgs);
    return nResult;
}
