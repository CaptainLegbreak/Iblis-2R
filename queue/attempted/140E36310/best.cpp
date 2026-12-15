typedef char* Args_140E36310;
extern "C" void __cdecl __va_start(Args_140E36310* pArgs, ...);

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, Args_140E36310 args);   // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them
__declspec(noreturn) void sub_000000014156F810(void* pEnv, int nValue);   // 0x000000014156F810

inline int Format_140E36310(char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, Args_140E36310 args)
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 2, pBuffer, nCount, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

inline int Vsnprintf_140E36310(char* pBuffer, unsigned long long nCount, const char* pFormat, Args_140E36310 args)
{
    return Format_140E36310(pBuffer, nCount, pFormat, nullptr, args);
}

struct Error_140E36310
{
    int nCode;                      // 0x00
    int bHasMessage;                // 0x04
    char szMessage[0x50];           // 0x08
    int bJump;                      // 0x58
    char pad5C[0x60 - 0x5C];
    char tJumpBuffer[0x100];        // 0x60
};

inline int SetMessage_140E36310(Error_140E36310* pError, const char* pFormat, Args_140E36310 args)
{
    int nLength = Vsnprintf_140E36310(pError->szMessage, sizeof(pError->szMessage) - 1, pFormat, args);
    pError->szMessage[sizeof(pError->szMessage) - 1] = 0;
    return nLength;
}

// Records an error code and an optional formatted message, then jumps back to the handler if one is set.
// 0x0000000140E36310
void sub_0000000140E36310(Error_140E36310* pError, int nCode, const char* pFormat, ...)
{
    pError->nCode = nCode;
    pError->bHasMessage = 0;
    if (pFormat)
    {
        pError->bHasMessage = 1;
        Args_140E36310 args;
        __va_start(&args, pFormat);
        SetMessage_140E36310(pError, pFormat, args);
    }
    if (pError->bJump)
        sub_000000014156F810(pError->tJumpBuffer, pError->nCode);
}
