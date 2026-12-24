typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)
extern "C" int __cdecl common_vsprintf_s(unsigned __int64 nOptions, char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs);   // 0x00000001414F1808
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void* sub_00000001400C5D20();   // 0x00000001400C5D20

inline int VSPrintfSL_140B40350(char* pBuffer, unsigned __int64 nBufferCount, const char* szFormat, void* pLocale, va_list pArgs)
{
    int nResult = common_vsprintf_s(*(unsigned __int64*)sub_00000001400C5D20(), pBuffer, nBufferCount, szFormat, pLocale, pArgs);
    return nResult < 0 ? -1 : nResult;
}

inline int VSPrintfS_140B40350(const char* szFormat, va_list pArgs, char* pBuffer)
{
    return VSPrintfSL_140B40350(pBuffer, 0x104, szFormat, nullptr, pArgs);
}

// Formats into a MAX_PATH (260) buffer.
// 0x0000000140B40350
int sub_0000000140B40350(char (&szBuffer)[0x104], const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    return VSPrintfS_140B40350(szFormat, pArgs, szBuffer);
}
