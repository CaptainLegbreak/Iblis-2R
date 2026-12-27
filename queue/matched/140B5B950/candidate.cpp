extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);         // 0x00000001414E2C00
extern "C" unsigned long long strlen(const char* sz);
extern "C" long _InterlockedIncrement(volatile long* pValue);
extern "C" long _InterlockedDecrement(volatile long* pValue);
#pragma intrinsic(memcpy, memset, strlen, _InterlockedIncrement, _InterlockedDecrement)

struct _SYSTEMTIME
{
    unsigned short wYear;                   // 0x00
    unsigned short wMonth;                  // 0x02
    unsigned short wDayOfWeek;              // 0x04
    unsigned short wDay;                    // 0x06
    unsigned short wHour;                   // 0x08
    unsigned short wMinute;                 // 0x0A
    unsigned short wSecond;                 // 0x0C
    unsigned short wMilliseconds;           // 0x0E
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szFileName, unsigned long nSize);   // 0x000000014154E7E0
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* szWide,
    int nWide, char* szMulti, int nMulti, const char* szDefault, int* pUsedDefault);   // 0x000000014154EA90
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(_SYSTEMTIME* pTime);                              // 0x000000014154E460
extern "C" __declspec(dllimport) int __stdcall GetUserNameW(wchar_t* szName, unsigned long* pnSize);           // 0x000000014154E088
extern "C" __declspec(dllimport) int __stdcall GetComputerNameW(wchar_t* szName, unsigned long* pnSize);       // 0x000000014154E4C8

struct Stream_BD26C0;

unsigned long sub_0000000140B57AD0(Stream_BD26C0* p, const char* format, ...);   // 0x0000000140B57AD0

typedef unsigned long (*LogLineProc)(Stream_BD26C0* p, const char* format, ...);

extern volatile long g_0000000141E3F58C;     // 0x0000000141E3F58C
typedef char MonthName[4];
extern const MonthName g_0000000141C2D888[12];   // 0x0000000141C2D888

static inline void SStrCopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

static __forceinline void LogSeparatorLine(LogLineProc pfnLogLine, Stream_BD26C0* pStream, char ch, int bLongLine)
{
    const unsigned int nLength = bLongLine ? 78 : 40;
    char szLine[80];
    memset(szLine, ch, nLength);
    szLine[nLength] = 0;
    pfnLogLine(pStream, "%s", szLine);
}

static __forceinline void LogExePath(LogLineProc pfnLogLine, Stream_BD26C0* pStream)
{
    wchar_t wszPath[260];
    if (!GetModuleFileNameW(nullptr, wszPath, 260))
    {
        return;
    }
    char szPath[260];
    if (!WideCharToMultiByte(65001, 0, wszPath, -1, szPath, 260, nullptr, nullptr))
    {
        return;
    }
    pfnLogLine(pStream, "%-10s%s", "Exe:", szPath);
}

static __forceinline void LogDateTime(LogLineProc pfnLogLine, Stream_BD26C0* pStream, const _SYSTEMTIME* pTime)
{
    const char chMeridiem = pTime->wHour < 12 ? 'A' : 'P';
    unsigned short nHour = pTime->wHour;
    if (nHour > 12)
    {
        nHour -= 12;
    }
    else if (!nHour)
    {
        nHour = 12;
    }
    pfnLogLine(pStream, "%-10s%3s %2d, %4d %2d:%02d:%02d.%03d %cM", "Time:", g_0000000141C2D888[pTime->wMonth - 1], pTime->wDay,
        pTime->wYear, nHour, pTime->wMinute, pTime->wSecond, pTime->wMilliseconds, chMeridiem);
}

static __forceinline void LogUserName(LogLineProc pfnLogLine, Stream_BD26C0* pStream)
{
    unsigned long nSize = 257;
    wchar_t wszName[257];
    bool bSuccess = GetUserNameW(wszName, &nSize) != 0;
    char szName[257];
    if (bSuccess)
    {
        bSuccess = WideCharToMultiByte(65001, 0, wszName, -1, szName, 257, nullptr, nullptr) != 0;
    }
    if (!bSuccess)
    {
        SStrCopySafe(szName, "<unknown>", sizeof(szName));
    }
    pfnLogLine(pStream, "%-10s%s", "User:", szName);
}

static __forceinline void LogComputerName(LogLineProc pfnLogLine, Stream_BD26C0* pStream)
{
    unsigned long nSize = 16;
    wchar_t wszName[16];
    bool bSuccess = GetComputerNameW(wszName, &nSize) != 0;
    char szName[16];
    if (bSuccess)
    {
        bSuccess = WideCharToMultiByte(65001, 0, wszName, -1, szName, 16, nullptr, nullptr) != 0;
    }
    if (!bSuccess)
    {
        SStrCopySafe(szName, "<unknown>", sizeof(szName));
    }
    pfnLogLine(pStream, "%-10s%s", "Computer:", szName);
}

// Starts a crash report: the program's path, the time, and the names of the user and the computer. Only the first of several
// threads that crash together writes it.
// 0x0000000140B5B950
void sub_0000000140B5B950(int, LogLineProc, Stream_BD26C0* pStream, const char*, const _SYSTEMTIME* pTime)
{
    const LogLineProc pfnLogLine = sub_0000000140B57AD0;
    if (_InterlockedIncrement(&g_0000000141E3F58C) == 1)
    {
        LogSeparatorLine(pfnLogLine, pStream, '=', 1);
        LogExePath(pfnLogLine, pStream);
        _SYSTEMTIME tNow;
        if (!pTime)
        {
            GetLocalTime(&tNow);
            pTime = &tNow;
        }
        LogDateTime(pfnLogLine, pStream, pTime);
        LogUserName(pfnLogLine, pStream);
        LogComputerName(pfnLogLine, pStream);
        LogSeparatorLine(pfnLogLine, pStream, '-', 1);
    }
    _InterlockedDecrement(&g_0000000141E3F58C);
}
