// 0x0000000141399200  converts a broken-down UTC date and time (microsecond field) to microseconds since 1970.

typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef int BOOL;

struct _SYSTEMTIME
{
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
};

struct _FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

extern "C" __declspec(dllimport) BOOL __stdcall SystemTimeToFileTime(const _SYSTEMTIME* lpSystemTime, _FILETIME* lpFileTime);

struct DateTime_141399200
{
    int nYear;          // 0x00
    int nMonth;         // 0x04
    int nDay;           // 0x08
    int nHour;          // 0x0C
    int nMinute;        // 0x10
    int nSecond;        // 0x14
    int nMicrosecond;   // 0x18
    int nDayOfWeek;     // 0x1C
};

// 0x0000000141399200
bool sub_0000000141399200(const DateTime_141399200* pTime, unsigned long long* pMicroseconds)
{
    _SYSTEMTIME tSystem;
    tSystem.wYear = (WORD)pTime->nYear;
    tSystem.wMonth = (WORD)pTime->nMonth;
    tSystem.wDay = (WORD)pTime->nDay;
    tSystem.wDayOfWeek = (WORD)pTime->nDayOfWeek;
    tSystem.wHour = (WORD)pTime->nHour;
    tSystem.wMinute = (WORD)pTime->nMinute;
    tSystem.wSecond = (WORD)pTime->nSecond;
    tSystem.wMilliseconds = (WORD)(pTime->nMicrosecond / 1000);
    _FILETIME tFile;
    if (!SystemTimeToFileTime(&tSystem, &tFile))
        return false;
    unsigned long long nTicks = *(unsigned long long*)&tFile;
    *pMicroseconds = (nTicks - 116444736000000000ull) / 10;
    return true;
}
