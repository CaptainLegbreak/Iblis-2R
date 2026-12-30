#include <string.h>
typedef unsigned __int64 uint64_t;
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

struct D2TimeZoneInfoStrc
{
    int nBias;                              // 0x00
    char unk0x04[0xAC - 0x04];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(D2TimeZoneInfoStrc* pTimeZoneInfo);

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
D2LogDateStrc sub_0000000140B4E020(uint64_t nTime, int nBias);   // 0x0000000140B4E020
extern int gnTimeZoneBias;   // 0x0000000141C44230

struct Ticks { long long n; };
inline uint64_t ToNanoseconds(const Ticks& t)
{
    // non-original: a loop that runs once and does nothing; it keeps the multiplication behind the subtraction.
    for (int nOnce = 1; nOnce; --nOnce) {}
    return t.n * 100;
}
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

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140099430();   // 0x0000000140099430
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
struct StringView
{
    const char* pText;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView(const char* szText, unsigned long long nLength) : pText(szText), nSize(nLength) {}
    StringView(const char* szText) : pText(szText), nSize(*szText ? strlen(szText) : 0) {}
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
void sub_0000000140B4E450(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, const D2LogDateStrc* pDate);   // 0x0000000140B4E450
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void append(const StringView& tText) { append(tText.pText, tText.nSize); }
    void push_back(char c)
    {
        const unsigned long long n = nSize + 1;
        reserve(n);
        pData[nSize] = c;
        pData[n] = 0;
        nSize = n;
    }
};
struct Clock_140C34680
{
    char pad000[0x198];
    String_1400357E0 tText;                 // 0x198
};
inline const char* GetString(StringView tName) { return sub_0000000140477D70(&tName); }

template <int n> inline void Format(char (&szBuffer)[n], const char* szFormat, const D2LogDateStrc& tDate) { sub_0000000140B4E450(szBuffer, n, szFormat, &tDate); }
// Adds a line with the time of day to the text, when the player wants the clock.
// 0x0000000140C34680
void sub_0000000140C34680(Clock_140C34680* pWidget)
{
    if (!sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140099430())))
        return;
    char szTime[0x100];
    const uint64_t nNow = LOGMANAGER_GetTime();
    const D2LogDateStrc tDate = sub_0000000140B4E020(nNow, LOGMANAGER_GetTimeZoneBias());
    const StringView tName("HUDWarningsShowClockFormat", 26);
    sub_0000000140B4E450(szTime, sizeof(szTime), sub_0000000140477D70(&tName), &tDate);
    String_1400357E0& tText = pWidget->tText;
    tText.append(StringView(szTime));
    pWidget->tText.push_back('\n');
}
