#include <new>
#include <string.h>
typedef long long __time64_t;
typedef char* va_list_140279340;
extern "C" void __cdecl __va_start(va_list_140279340*, ...);
#pragma intrinsic(__va_start)

namespace{
__declspec(noinline)
// 0x0000000140279340
static void sub_0000000140279340(void* pA, const char* szFormat, ...)
{
    va_list_140279340 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
}
struct NullOpt_14027AE60 {};
static const NullOpt_14027AE60 g_tNullOpt = {};
// The game's own optional value: the flag is set before the value is copied.
template <class T> struct Optional_14027AE60
{
    T tValue;       // 0x00
    bool bSet;                              // 0x08

    __forceinline T* Ptr() { return reinterpret_cast<T*>(this); }
    __forceinline Optional_14027AE60(NullOpt_14027AE60) : bSet(false) {}
    __forceinline Optional_14027AE60(const T& t) { bSet = true; new (&tValue) T(t); }
    __forceinline void Construct(const T& t) { bSet = true; new (Ptr()) T(t); }
};
struct DesecrateConfig_14027AE60
{
    long long nStartTime;                   // 0x00
    long long nEndTime;                     // 0x08
    unsigned int nActiveMinutes;            // 0x10
    unsigned int nBreakMinutes;             // 0x14
};
template <class T> static __forceinline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
static __forceinline unsigned int GetActiveSeconds(const DesecrateConfig_14027AE60* pConfig) { return pConfig->nActiveMinutes * 60; }
static __forceinline unsigned int GetBreakSeconds(const DesecrateConfig_14027AE60* pConfig) { return pConfig->nBreakMinutes * 60; }
static __forceinline unsigned int GetCycleSeconds(const DesecrateConfig_14027AE60* pConfig) { return GetActiveSeconds(pConfig) + GetBreakSeconds(pConfig); }
static __forceinline long long FloorDivide(long long nValue, long long nDivisor)
{
    return nValue >= 0 ? nValue / nDivisor : (nValue - nDivisor + 1) / nDivisor;
}
static __forceinline int GetIndexAt(const DesecrateConfig_14027AE60* pConfig, long long nTime)
{
    const long long nStart = pConfig->nStartTime;
    const unsigned int nCycle = GetCycleSeconds(pConfig);
    const long long nIndex = FloorDivide(nTime - nStart, nCycle);
    return nIndex <= -1 ? -1 : (int)nIndex;
}
static __forceinline long long GetStartTime(const DesecrateConfig_14027AE60* pConfig, int nIndex)
{
    const long long nStart = pConfig->nStartTime;
    const unsigned int nCycle = GetCycleSeconds(pConfig);
    return nStart + (long long)nIndex * nCycle;
}
static __forceinline long long GetBreakStartTime(const DesecrateConfig_14027AE60* pConfig, int nIndex)
{
    const long long nStart = GetStartTime(pConfig, nIndex);
    const unsigned int nActive = GetActiveSeconds(pConfig);
    return nStart + nActive;
}


__time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94
DesecrateConfig_14027AE60* sub_0000000140279E90(long long nTime, bool* pFound);   // 0x0000000140279E90
// iblis: differs this unit declares it on its own view of the same types
DesecrateConfig_14027AE60* sub_000000014027A0E0(long long nTime);   // 0x000000014027A0E0
// iblis: differs this unit declares it on its own view of the same types

// When the next terror zone starts: within the schedule that runs now, or with the schedule that comes next.
// 0x000000014027AD30
Optional_14027AE60<long long> sub_000000014027AD30()
{
    const long long nNow = common_time(nullptr);
    DesecrateConfig_14027AE60* pConfig = sub_0000000140279E90(nNow, nullptr);
    if (!pConfig)
    {
        sub_0000000140279340(const_cast<char*>("Desecrate"), "DesecrateGetNextZoneStartTime - No config found.");
        DesecrateConfig_14027AE60* pNext = sub_000000014027A0E0(nNow);
        if (!pNext)
            return g_tNullOpt;
        return pNext->nStartTime;
    }
    int nIndex = GetIndexAt(pConfig, nNow);
    if (nIndex < 0)
    {
        sub_0000000140279340(const_cast<char*>("Desecrate"), "DesecrateGetNextZoneStartTime - Attempting to get the start time of desecrateNum %d. Resetting to 0.", nIndex);
        nIndex = 0;
    }
    else
        ++nIndex;
    const long long nTime = GetStartTime(pConfig, nIndex);
    if (nTime >= pConfig->nEndTime)
        return pConfig->nEndTime;
    return nTime;
}
