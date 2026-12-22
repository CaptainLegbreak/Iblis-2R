// LOGMANAGER_OpenDatedLogFile (Fog LogManager.cpp). Shape from Iblis-Codex's 1.14d body (0x0040EBD0, credit Codex).
// D2R reads the clock as nanoseconds and converts it with the cached time-zone bias. LTCG propagated the constant
// arguments of every caller into this function: the mode is always "a" and the output size 0x104, so the body uses
// them as constants (the parameters stay, unread). SStrCopy is inlined.
typedef unsigned __int64 uint64_t;
typedef unsigned __int64 size_t;
typedef unsigned int uint32_t;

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
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, size_t nSize);
extern "C" size_t __cdecl strlen(const char* szString);
extern "C" int __cdecl fclose(_iobuf* pFile);

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
D2LogDateStrc sub_0000000140BC83C0(uint64_t nTime, int nBias);   // 0x0000000140BC83C0
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);   // 0x0000000140BD20D0
_iobuf* sub_0000000140BBA8F0(const char* szPath, const char* szMode);   // 0x0000000140BBA8F0
extern int gnTimeZoneBias;   // 0x0000000141D33450
extern char gszLogPrefix[];   // 0x0000000141D0B130

inline int LOGMANAGER_GetTimeZoneBias()
{
    if (gnTimeZoneBias == -1)
    {
        D2TimeZoneInfoStrc tTimeZoneInfo;
        memset(&tTimeZoneInfo, 0, sizeof(tTimeZoneInfo));
        const unsigned long dwZoneId = GetTimeZoneInformation(&tTimeZoneInfo);
        int nBias = *(int volatile*)&tTimeZoneInfo.nBias;
        if (dwZoneId == 2)
            nBias -= 60;
        gnTimeZoneBias = -nBias;
    }
    return gnTimeZoneBias;
}

inline void SStrCopy(char* szDest, const char* szSource, size_t nDestSize)
{
    const size_t nLength = strlen(szSource);
    const size_t nCopy = nLength < nDestSize - 1 ? nLength : nDestSize - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// 0x00000001407D0DD0
_iobuf* LOGMANAGER_OpenDatedLogFile(const char* szName, D2LogDateStrc* pTime, const char* szMode, int* pbNew, char* szPathOut, unsigned int nPathOutSize)
{
    char szPath[0x104];

    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const uint64_t nNow = (tTime.qwValue - 0x19DB1DED53E8000) * 100;

    *pTime = sub_0000000140BC83C0(nNow, LOGMANAGER_GetTimeZoneBias());

    SStrPrintf(szPath, sizeof(szPath), "%s%s%02d%02d%02d.txt", gszLogPrefix, szName, pTime->nYear % 100, pTime->nMonth + 1, pTime->nDay);
    if (szPathOut)
    {
        SStrCopy(szPathOut, szPath, 0x104);
    }
    if (pbNew)
    {
        *pbNew = 1;
        _iobuf* pFile = sub_0000000140BBA8F0(szPath, "r");
        if (pFile)
        {
            fclose(pFile);
            *pbNew = 0;
        }
    }
    return sub_0000000140BBA8F0(szPath, "a");
}
