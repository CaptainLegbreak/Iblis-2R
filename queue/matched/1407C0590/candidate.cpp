// ERRORMANAGER_RaiseErrorReport (Fog ErrorManager.cpp). Shape from Iblis-Codex's 1.14d body (0x00408900, credit
// Codex). In D2R the source-path prefix is empty (its length is cached in a static), ERRORMANAGER_StripSourcePath is
// inlined, and the error report also gets a global flag.
typedef unsigned __int64 size_t;
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" size_t __cdecl strlen(const char* szString);

int sub_00000001407C03C0(const char* szFile, int nLine, const char* szFormat);   // 0x00000001407C03C0
void sub_00000001407D0440(const char* szPrefix, const char* szFormat, ...);   // 0x00000001407D0440
void sub_00000001407D04B0();   // 0x00000001407D04B0
typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);   // 0x0000000140BD20D0
void sub_00000001407BF670(const char* szText, const char* szMessage, int nArg3, int nArg4, int nLine, int nArg6, bool bArg7);   // 0x00000001407BF670

extern int gbWritingCrashReport;   // 0x0000000141EF818C
extern size_t gnSourcePathLength;   // 0x0000000141F6FE60
extern const char* const gaszErrorTypeNames[];   // 0x000000014165AAE0
extern bool g_0000000141DEB0AA;   // 0x0000000141DEB0AA

inline const char* ERRORMANAGER_StripSourcePath(const char* szFile)
{
    size_t nLength = gnSourcePathLength;
    if (!nLength)
    {
        gnSourcePathLength = strlen("");
        nLength = gnSourcePathLength;
    }
    if (strlen(szFile) > nLength)
        return szFile + nLength;
    return szFile;
}

// 0x00000001407C0590
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...)
{
    char szMessage[0x400];
    char szText[0x800];
    const int nErrorType = nType;
    if (nErrorType == 10)
    {
        szFile = "";
    }
    if (sub_00000001407C03C0(szFile, nLine, szFormat))
    {
        return;
    }
    gbWritingCrashReport = 1;
    if (!szFormat)
    {
        szFormat = "<no reason given>";
    }
    sub_00000001407D0440("", "%s", "---finished error callback---\n");
    sub_00000001407D04B0();
    int bFatal = nErrorType == 5 || nErrorType == 6 || nErrorType == 2 || nErrorType == 10;
    if (!IsDebuggerPresent() && nErrorType != 10)
    {
        va_list args;
        va_start(args, szFormat);
        sub_0000000140BD2030(szMessage, sizeof(szMessage), szFormat, args);
        SStrPrintf(szText, sizeof(szText), "[%s] (%s) failed at %s(%i)", gaszErrorTypeNames[nErrorType], szMessage, ERRORMANAGER_StripSourcePath(szFile), nLine);
        sub_00000001407BF670(szText, szMessage, 0, 0, nLine, 0, g_0000000141DEB0AA);
    }
    if (!bFatal)
    {
        gbWritingCrashReport = 0;
    }
}
