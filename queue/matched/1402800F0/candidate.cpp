// The shape follows the Debug build's source for this function (Iblis-2R-Debug 0x140A26760), with its time helper
// written out as in 0x14075FE90.
typedef unsigned __int64 uint64_t;
typedef unsigned int uint32_t;
typedef char* va_list;

struct _iobuf;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

union D2LargeTimeStrc
{
    struct
    {
        uint32_t dwLow;                     // 0x00
        uint32_t dwHigh;                    // 0x04
    };
    uint64_t qwValue;                       // 0x00
};

struct D2LogDateStrc
{
    int nUnused;                            // 0x00
    int nSecond;                            // 0x04
    int nMinute;                            // 0x08
    int nHour;                              // 0x0C
    int nDay;                               // 0x10
    int nMonth;                             // 0x14
    int nYear;                              // 0x18
    int nWeekDay;                           // 0x1C
    int nYearDay;                           // 0x20
    int nDST;                               // 0x24
};

struct D2TimeZoneInfoStrc
{
    int nBias;                              // 0x00
    char unk0x04[0xAC - 0x04];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(D2TimeZoneInfoStrc* pTimeZoneInfo);
extern "C" unsigned long long __cdecl strlen(const char* szString);
extern "C" char* __cdecl strcat(char* szDest, const char* szSource);
extern "C" unsigned long long __cdecl fwrite(const void* pData, unsigned long long nSize, unsigned long long nCount, _iobuf* pFile);
extern "C" int __cdecl fflush(_iobuf* pFile);

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
D2LogDateStrc sub_0000000140B4E020(uint64_t nTime, int nBias);   // 0x0000000140B4E020
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);   // 0x0000000140B57420
long long sub_0000000140B57380(char* pBuffer, unsigned long long nCount, const char* pFormat, va_list args);   // 0x0000000140B57380
extern int gnTimeZoneBias;   // 0x0000000141C44230
extern bool g_0000000141DEBF75;   // 0x0000000141DEBF75
extern _iobuf* g_0000000141DEBFE8;   // 0x0000000141DEBFE8

inline uint64_t LOGMANAGER_GetTime()
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    return (tTime.qwValue - 0x19DB1DED53E8000) * 100;
}

inline int LOGMANAGER_GetTimeZoneBias()
{
    if (gnTimeZoneBias == -1)
    {
        D2TimeZoneInfoStrc tTimeZoneInfo = {};
        if (GetTimeZoneInformation(&tTimeZoneInfo) == 2)
            tTimeZoneInfo.nBias -= 60;
        gnTimeZoneBias = -tTimeZoneInfo.nBias;
    }
    return gnTimeZoneBias;
}

// Writes the time of day in front of a line; the date's first field holds nanoseconds.
inline uint64_t LOGMANAGER_PrintTime(char* szBuffer, uint64_t nBufferSize)
{
    const uint64_t nNow = LOGMANAGER_GetTime();
    const D2LogDateStrc tDate = sub_0000000140B4E020(nNow, LOGMANAGER_GetTimeZoneBias());
    return (unsigned int)SStrPrintf(szBuffer, nBufferSize, "%02u:%02u:%02u.%03u\t", tDate.nHour, tDate.nMinute, tDate.nSecond, tDate.nUnused / 1000000);
}

// Writes one line to the open log file. No caller's file argument is read: the code uses the global.
// 0x00000001402800F0
void sub_00000001402800F0(_iobuf* pFile, int nA, int nB, int nC, int nD, const char* szFile, int nLine, const char* szFormat, va_list pArgs)
{
    _iobuf* const pLog = g_0000000141DEBFE8;
    char szLine[512];
    if (!g_0000000141DEBF75)
        return;
    char* szEnd = szLine;
    uint64_t nLeft = 500;
    uint64_t nWritten = LOGMANAGER_PrintTime(szEnd, nLeft);
    szEnd += nWritten;
    nLeft -= nWritten;
    nWritten = (unsigned int)SStrPrintf(szEnd, nLeft, "%01u\t%01u\t%01u\t%02u\t%.50s\t%.5u\t", nA, nB, nC, nD, szFile, nLine);
    szEnd += nWritten;
    nLeft -= nWritten;
    strcat(szEnd + (unsigned int)sub_0000000140B57380(szEnd, nLeft, szFormat, pArgs), "\n");
    fwrite(szLine, strlen(szLine), 1, pLog);
    fflush(pLog);
}
