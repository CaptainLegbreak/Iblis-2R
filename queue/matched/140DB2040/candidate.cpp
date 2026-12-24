typedef char* Args_140DB2040;
extern "C" void __cdecl __va_start(Args_140DB2040* pArgs, ...);

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, Args_140DB2040 args);   // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them
__declspec(noreturn) void sub_00000001414E11D0(void* pEnv, int nValue);   // 0x00000001414E11D0

inline int Format_140DB2040(char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, Args_140DB2040 args)
{
    int nResult = sub_00000001414F1794(*static_cast<unsigned long long*>(sub_00000001400C5D20()) | 2, pBuffer, nCount, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}

inline int Vsnprintf_140DB2040(char* pBuffer, unsigned long long nCount, const char* pFormat, Args_140DB2040 args)
{
    return Format_140DB2040(pBuffer, nCount, pFormat, nullptr, args);
}

inline int SetMessage_140DB2040(char* szBuffer, unsigned long long N, const char* pFormat, Args_140DB2040 args)
{
    int nLength = Vsnprintf_140DB2040(szBuffer, N - 1, pFormat, args);
    szBuffer[N - 1] = 0;
    return nLength;
}

struct Error_140DB2040
{
    int nCode;                      // 0x00
    int bHasMessage;                // 0x04
    char szMessage[0x50];           // 0x08
    int bJump;                      // 0x58
    char pad5C[0x60 - 0x5C];
    char tJumpBuffer[0x100];        // 0x60
};

// Records an error code and an optional formatted message, then jumps back to the handler if one is set.
// 0x0000000140DB2040
void sub_0000000140DB2040(Error_140DB2040* pError, int nCode, const char* pFormat, ...)
{
    pError->nCode = nCode;
    pError->bHasMessage = 0;
    if (pFormat)
    {
        pError->bHasMessage = 1;
        Args_140DB2040 args;
        __va_start(&args, pFormat);
        SetMessage_140DB2040(pError->szMessage, sizeof(pError->szMessage), pFormat, args);
    }
    if (pError->bJump)
        sub_00000001414E11D0(pError->tJumpBuffer, pError->nCode);
}

