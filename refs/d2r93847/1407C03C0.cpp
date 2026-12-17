// From Iblis-Codex's ERRORMANAGER_ReportNestedError (1.14d 0x004088C0, Source/Fog/Src/ErrorManager.cpp),
// with ERRORMANAGER_StripSourcePath and Storm's SStrLen inlined. D2R's prefix length folds to 45.
#include "D2Assert.h"

extern "C" unsigned long long strlen(const char* szString);

void LOGMANAGER_LogWritePrefixedLine(const char* szPrefix, const char* szFormat, ...);   // 0x0000000140A21BE0

extern "C" int gbWritingCrashReport;                    // 0x00000001434C1DC4
extern "C" unsigned long long gnSourcePrefixLength;     // 0x00000001434C2710

inline unsigned long long SStrLen(const char* szString)
{
#line 286 "Storm\\Storm\\include\\SStr.inl"
    D2_ASSERT(szString);
    return strlen(szString);
}

inline const char* ERRORMANAGER_StripSourcePath(const char* szFile)
{
    if (gnSourcePrefixLength == 0)
    {
        gnSourcePrefixLength = 45;
    }

    if (SStrLen(szFile) > gnSourcePrefixLength)
    {
        return szFile + gnSourcePrefixLength;
    }

    return szFile;
}

// 0x00000001409E8060
int ERRORMANAGER_ReportNestedError(const char* szFile, int nLine, const char* szMessage)
{
    if (gbWritingCrashReport)
    {
        LOGMANAGER_LogWritePrefixedLine("", "\n***** ENCOUNTERED ERROR DURING ERROR HANDLING!!!\n%s,%d\n%s\n*****", ERRORMANAGER_StripSourcePath(szFile), nLine, szMessage);
        return 1;
    }

    return 0;
}
