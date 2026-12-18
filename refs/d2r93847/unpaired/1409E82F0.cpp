// Adapted from Iblis-Codex ERRORMANAGER_DebugPrintV (1.14d). D2R formats the time from the clock helpers and
// prints through its own formatters; the va_list arrives in r8 (x64 has one convention).
typedef char* va_list;
typedef unsigned long long size_t;

struct D2RClockTimeStrc
{
    int nNanoseconds;                                // +0x00
    int nSecond;                                     // +0x04
    int nMinute;                                     // +0x08
    int nHour;                                       // +0x0C
};

void sub_0000000140078320(const char* szFormat, ...);   // 0x0000000140078320
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);    // 0x0000000140080DA0
void LOGMANAGER_LogWritePrefixed(const char* szPrefix, const char* szFormat, ...);   // 0x0000000140A22600
int sub_000000014122A5C0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A5C0
unsigned long long sub_000000014122C310();   // 0x000000014122C310
int sub_000000014122C340();   // 0x000000014122C340
struct D2RCalendarTimeStrc
{
    D2RClockTimeStrc tTime;                          // +0x00
    int nDay;                                        // +0x10
    int nMonth;                                      // +0x14
    int nYear;                                       // +0x18
    int nWeekDay;                                    // +0x1C
    int nYearDay;                                    // +0x20
    int nUnk24;                                      // +0x24
};

D2RCalendarTimeStrc sub_000000014122D8A0(unsigned long long nTime, int nOffset);   // 0x000000014122D8A0

extern "C" size_t strlen(const char* szString);
#pragma intrinsic(strlen)

// 0x00000001409E82F0
void ERRORMANAGER_DebugPrintV(unsigned int nFlags, const char* szFormat, va_list args)
{
    char szBuffer[0x1000];
    szBuffer[0] = 0;
    if (nFlags & 4)
    {
        const unsigned long long nTime = sub_000000014122C310();
        const D2RClockTimeStrc tTime = sub_000000014122D8A0(nTime, sub_000000014122C340()).tTime;
        sub_0000000140080DA0(szBuffer, 0x1000, "%02d:%02d:%02d.%03d    ", tTime.nHour, tTime.nMinute, tTime.nSecond, tTime.nNanoseconds / 1000000);
    }

    const size_t nLength = strlen(szBuffer);
    sub_000000014122A5C0(&szBuffer[nLength], 0x1000 - nLength, szFormat, args);
    if (!(nFlags & 2))
    {
        sub_0000000140078320("%s", szBuffer);
    }

    if (nFlags & 1)
    {
        LOGMANAGER_LogWritePrefixed("LOG", "%s", szBuffer);
    }
}
