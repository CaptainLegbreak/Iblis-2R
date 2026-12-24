typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)

extern "C" int __cdecl common_vsprintf_s(unsigned __int64 nOptions, char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);   // 0x00000001414F179C
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_00000001400C5D20();   // 0x00000001400C5D20

inline int _vsprintf_s_l_140B5C910(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs)
{
    int nResult = common_vsprintf_s(*(unsigned __int64*)sub_00000001400C5D20(), pBuffer, nBufferCount, szFormat, pLocale, pArgs);
    return nResult < 0 ? -1 : nResult;
}

inline int vsprintf_s_140B5C910(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, va_list pArgs)
{
    return _vsprintf_s_l_140B5C910(pBuffer, nBufferCount, szFormat, nullptr, pArgs);
}

// 0x0000000140B5C910
int sub_0000000140B5C910(char* pBuffer, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    int nResult = vsprintf_s_140B5C910(pBuffer, 10, szFormat, pArgs);
    return nResult;
}
