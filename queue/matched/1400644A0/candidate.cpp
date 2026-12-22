typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)
extern "C" int __cdecl common_vsprintf_s(unsigned __int64 nOptions, char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);   // 0x000000014157A764
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void* sub_000000014005F3D0();   // 0x000000014005F3D0

inline int VSPrintfSL_1400644A0(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs)
{
    int nResult = common_vsprintf_s(*(unsigned __int64*)sub_000000014005F3D0(), pBuffer, nBufferCount, szFormat, pLocale, pArgs);
    return nResult < 0 ? -1 : nResult;
}

inline int VSPrintfS_1400644A0(const char* szFormat, va_list pArgs, char* pBuffer)
{
    return VSPrintfSL_1400644A0(pBuffer, 0x104, szFormat, nullptr, pArgs);
}

// Formats into a MAX_PATH (260) buffer.
// 0x00000001400644A0
int sub_00000001400644A0(char (&szBuffer)[0x104], const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    return VSPrintfS_1400644A0(szFormat, pArgs, szBuffer);
}
