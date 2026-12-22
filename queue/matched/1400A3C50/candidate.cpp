// sscanf: reads formatted values from a string through the runtime's common scanner.
typedef unsigned long long size_t;
typedef char* va_list;
typedef struct __crt_locale_pointers* _locale_t;

extern "C" void __cdecl __va_start(va_list* pArgs, ...);

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) unsigned long long* sub_00000001400A3C40();   // 0x00000001400A3C40
// iblis: differs this unit uses the type it needs of it

extern "C" int __cdecl __stdio_common_vsscanf(unsigned long long nOptions, const char* pBuffer, size_t nBufferCount,
                                              const char* pFormat, _locale_t pLocale, va_list pArgs);

inline int __cdecl VsscanfL_1400A3C50(const char* const pFormat, const char* const pBuffer, const _locale_t pLocale, va_list pArgs)
{
    return __stdio_common_vsscanf(*sub_00000001400A3C40(), pBuffer, (size_t)-1, pFormat, pLocale, pArgs);
}

// 0x00000001400A3C50
int __cdecl sub_00000001400A3C50(const char* const pBuffer, const char* const pFormat, ...)
{
    int nResult;
    va_list pArgs;
    __va_start(&pArgs, pFormat);
    nResult = VsscanfL_1400A3C50(pFormat, pBuffer, nullptr, pArgs);
    pArgs = (va_list)0;
    return nResult;
}
