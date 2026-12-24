// SErrReportNamedResourceLeak (Storm SERR.CPP). Shape from Iblis-Codex's 1.14d body (0x0041D010, credit Codex).
// In D2R the error output mode is constant, so only the debug-string branch is left; SRegLoadValue's key name and
// flags were propagated into it at link time (build/ltcg_dropped_args.json).
int SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int dwFlags, unsigned int* pValue);   // 0x0000000140B59590
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);   // 0x0000000140B57420
void* sub_000000014005D0C0(const char* pszFormat, ...);   // 0x000000014005D0C0

extern int gbDebugMemoryLoaded;   // 0x0000000141E81A20
extern unsigned int gdwDebugMemory;   // 0x0000000141E81B34

// 0x0000000140B59030
void SErrReportNamedResourceLeak(const char* szName, const char* szDetail)
{
    if (!gbDebugMemoryLoaded)
    {
        gbDebugMemoryLoaded = 1;
        SRegLoadValue("Internal", "Debug Memory", 0, &gdwDebugMemory);
    }
    if (!gdwDebugMemory)
        return;

    char szText[0x100];
    if (szDetail && *szDetail)
        SStrPrintf(szText, 0x100, "%s (%s)", szName, szDetail);
    else
        SStrPrintf(szText, 0x100, "%s", szName);

    char szOutput[0xC8];
    SStrPrintf(szOutput, 0xC8, "Storm Error : handle never released -- %s\n", szText);
    sub_000000014005D0C0(szOutput);
}
