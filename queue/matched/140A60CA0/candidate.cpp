typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
#define va_end(ap) ((void)(ap = (va_list)0))

extern "C" int __stdio_common_vsscanf(unsigned long long nOptions, const char* szBuffer, unsigned long long nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) unsigned long long* sub_00000001400A3C40();   // 0x00000001400A3C40
// iblis: differs the same function, seen through the types this unit names

inline int VsscanfSL(const char* const szBuffer, const char* const szFormat, void* const pLocale, va_list pArgs)
{
    return __stdio_common_vsscanf(*sub_00000001400A3C40() | 1, szBuffer, (unsigned long long)-1, szFormat, pLocale, pArgs);
}

inline int VsscanfS(const char* const szBuffer, const char* const szFormat, va_list pArgs)
{
    return VsscanfSL(szBuffer, szFormat, nullptr, pArgs);
}

// sscanf_s: secure scanf over a string.
// 0x0000000140A60CA0
int sub_0000000140A60CA0(const char* const szBuffer, const char* const szFormat, ...)
{
    int nResult;
    va_list pArgs;
    va_start(pArgs, szFormat);
    nResult = VsscanfS(szBuffer, szFormat, pArgs);
    va_end(pArgs);
    return nResult;
}
