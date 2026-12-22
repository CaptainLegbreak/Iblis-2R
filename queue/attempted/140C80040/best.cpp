// Formats the current local time as "%FT%T%z" (the time zone bias read once with GetTimeZoneInformation, daylight
// time included), then stores the value in the registry (+0x508728) and passes the second argument to 0x140C37900.
#include <string.h>
struct D2FileTimeStrc{unsigned int dwLowDateTime,dwHighDateTime;};
union D2LargeTimeStrc{struct{unsigned int dwLow,dwHigh;};unsigned long long qwValue;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40

struct SYSTEMTIME_140C80040 { unsigned short a[8]; };
struct TIME_ZONE_INFORMATION_140C80040
{
    long Bias;
    wchar_t StandardName[32];
    SYSTEMTIME_140C80040 StandardDate;
    long StandardBias;
    wchar_t DaylightName[32];
    SYSTEMTIME_140C80040 DaylightDate;
    long DaylightBias;
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(TIME_ZONE_INFORMATION_140C80040* pInfo);

extern int g_0000000141D33450;   // 0x0000000141D33450

struct Tm_140C80040
{
    int a[10];
};
Tm_140C80040* sub_0000000140BC83C0(Tm_140C80040* pResult, long long nNanoseconds);   // 0x0000000140BC83C0
unsigned long long sub_0000000140BC87F0(char* pBuffer, unsigned long long nSize, const char* szFormat, const Tm_140C80040* pTime);   // 0x0000000140BC87F0

struct Registry_140C062C0
{
    char pad[0x508728];
    int n508728;                            // 0x508728
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C37900(void* pObject, void* pArg);   // 0x0000000140C37900

struct Object_140C80040
{
    char pad00[0x60];
    void* p60;                              // 0x60
};

// 0x0000000140C80040
void sub_0000000140C80040(Object_140C80040* pThis, void* pArg, int nValue)
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    long long nNanos = ((long long)time.qwValue - 0x19DB1DED53E8000LL) * 100;
    int nOffset = g_0000000141D33450;
    if (nOffset == -1)
    {
        TIME_ZONE_INFORMATION_140C80040 tInfo;
        memset(&tInfo, 0, sizeof(tInfo));
        unsigned long nResult = GetTimeZoneInformation(&tInfo);
        int nBias = tInfo.Bias;
        if (nResult == 2)
            nBias -= 60;
        nOffset = -nBias;
        g_0000000141D33450 = nOffset;
    }
    Tm_140C80040 tTime;
    Tm_140C80040 tTemp;
    tTime = *sub_0000000140BC83C0(&tTemp, nNanos);
    char szBuffer[0x100];
    sub_0000000140BC87F0(szBuffer, sizeof(szBuffer), "%FT%T%z", &tTime);
    sub_0000000140C062C0()->n508728 = nValue;
    sub_0000000140C37900(pThis->p60, pArg);
}
