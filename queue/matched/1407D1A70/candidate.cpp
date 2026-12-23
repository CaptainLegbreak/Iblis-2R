// LOGMANAGER_SweepLogFile (LogManager.cpp): deletes a dated log file older than six days. Named from Iblis-Codex's
// 1.14d pairing (0x0040F3D0, credit Codex); the D2R body is rewritten: the date is parsed from the file name after the
// last separator, and times are compared in nanoseconds.
typedef unsigned __int64 uint64_t;
typedef __int64 int64_t;
typedef unsigned int uint32_t;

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

struct D2LogManagerStrc
{
    char unk0x00[0x08];
    const char* szDirectory;                // 0x08
};

struct D2LogFindDataStrc
{
    char unk0x00[0x0C];
    char szFileName[1];                     // 0x0C
};

void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50
struct DateTime_140BC86A0;
long long sub_0000000140BC86A0(const DateTime_140BC86A0* pTime);   // 0x0000000140BC86A0
unsigned long sub_0000000140BC6340(const char*path);   // 0x0000000140BC6340

inline const char* LOGMANAGER_GetFileName(const char* szPath)
{
    const char* pSeparator = nullptr;
    for (const char* pChar = szPath; *pChar; ++pChar)
    {
        if (*pChar == '/' || *pChar == '\\')
            pSeparator = pChar;
    }
    return pSeparator ? pSeparator + 1 : szPath;
}

// 0x00000001407D1A70
bool LOGMANAGER_SweepLogFile(D2LogManagerStrc* pLogManager, D2LogFindDataStrc* pFindData)
{
    char szPath[0x104];
    sub_0000000140BC6E70(szPath, sizeof(szPath), pLogManager->szDirectory, pFindData->szFileName);

    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const uint64_t nNow = (tTime.qwValue - 0x19DB1DED53E8000) * 100;

    const char* szFileName = LOGMANAGER_GetFileName(szPath);
    uint64_t nThen;
    {
        int nYear, nMonth, nDay;
        sub_00000001400A3C50(szFileName, "%2d%2d%2d", &nYear, &nMonth, &nDay);

        D2LogDateStrc tDate = {};
        tDate.nYear = nYear > 90 ? nYear : nYear + 100;
        tDate.nMonth = nMonth - 1;
        tDate.nDay = nDay;
        nThen = sub_0000000140BC86A0((const DateTime_140BC86A0*)&tDate);
    }

    if (nNow >= nThen && (int64_t)(nNow - nThen) >= 518400000000000)
        sub_0000000140BC6340(szPath);

    return true;
}
