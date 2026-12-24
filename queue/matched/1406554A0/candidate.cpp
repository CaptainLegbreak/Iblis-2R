#include <new>

typedef unsigned __int64 Time_1406554A0;

// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalTime_1406554A0
{
    alignas(Time_1406554A0) char aValue[sizeof(Time_1406554A0)];     // 0x00
    bool bHasValue;                            // 0x08

    Time_1406554A0& Get() { return *reinterpret_cast<Time_1406554A0*>(aValue); }
    const Time_1406554A0& Get() const { return *reinterpret_cast<const Time_1406554A0*>(aValue); }

    OptionalTime_1406554A0(Time_1406554A0 nValue)
    {
        new (&Get()) Time_1406554A0(nValue);
        bHasValue = true;
    }

    OptionalTime_1406554A0& operator=(const OptionalTime_1406554A0& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) Time_1406554A0(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};

struct Widget_1406554A0
{
    char aUnknown00[0x91];
    bool bActive;                           // 0x91
    char aUnknown92[6];
    OptionalTime_1406554A0 tStart;          // 0x98
    char aUnknownA8[0x50];
    int nCount;                             // 0xF8
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
void sub_0000000140655440(Widget_1406554A0* pWidget);   // 0x0000000140655440
// iblis: differs this unit's own view of the types; same registers and sizes

inline unsigned __int64 GetTime_1406554A0()
{
    __int64 nCounter;
    QueryPerformanceCounter(&nCounter);
    unsigned __int64 nTicks = nCounter;
    unsigned __int64 nFrequency = g_0000000141C2D860();
    return (nTicks / nFrequency) * 1000000000 + (nTicks % nFrequency) * 1000000000 / nFrequency;
}

// Starts the widget's timer, once, while it is active and has something to count; stops it otherwise.
// 0x00000001406554A0
void sub_00000001406554A0(Widget_1406554A0* pWidget)
{
    if (pWidget->bActive && pWidget->nCount > 0)
    {
        if (!pWidget->tStart.bHasValue)
        {
            pWidget->tStart = GetTime_1406554A0();
        }
    }
    else
    {
        sub_0000000140655440(pWidget);
    }
}
