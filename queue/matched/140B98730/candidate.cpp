union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern long long g_0000000142623138;    // 0x0000000142623138
extern bool g_0000000142623140;         // 0x0000000142623140

struct Time_140B98730
{
    long long nSeconds;
    int nMicroseconds;
};

struct Timers_140B98730
{
    char aPad0[0xB88];
    long long nTotal3;                  // 0xB88
    long long nTotal4;                  // 0xB90
    long long nTotal5;                  // 0xB98
    long long nTotal6;                  // 0xBA0
    long long nTotal7;                  // 0xBA8
    long long nElapsed10;               // 0xBB0
    Time_140B98730 tStart10;            // 0xBB8
    Time_140B98730 tStart;              // 0xBC8
    Time_140B98730 tMark1;              // 0xBD8
    Time_140B98730 tMark9;              // 0xBE8
    char aPadBF8[0xCBD - 0xBF8];
    bool bCounted7;                     // 0xCBD
};

static __forceinline long long ElapsedMicroseconds(Time_140B98730 tNow, Time_140B98730 tFrom)
{
    long long nSeconds = tNow.nSeconds - tFrom.nSeconds;
    if (nSeconds >= 9223372036854LL)
        return 0x7FFFFFFFFFFFFFFFLL;
    if (nSeconds <= -9223372036854LL)
        return (-0x7FFFFFFFFFFFFFFFLL - 1);
    return nSeconds * 1000000 - tFrom.nMicroseconds + tNow.nMicroseconds;
}

static __forceinline Time_140B98730 Now_140B98730()
{
    Time_140B98730 tNow;
    if (g_0000000142623140)
    {
        _LARGE_INTEGER li;
        QueryPerformanceCounter(&li);
        tNow.nSeconds = li.QuadPart / g_0000000142623138;
        tNow.nMicroseconds = (int)(li.QuadPart % g_0000000142623138 * 1000000 / g_0000000142623138);
    }
    else
    {
        unsigned long nTicks = GetTickCount();
        tNow.nSeconds = nTicks / 1000;
        tNow.nMicroseconds = (nTicks % 1000) * 1000;
    }

    return tNow;
}

// Reads the clock and records it against pTimers according to nEvent.
// 0x0000000140B98730
Time_140B98730 sub_0000000140B98730(Timers_140B98730* pTimers, int nEvent)
{
    const Time_140B98730 tNow = Now_140B98730();

    long long* pTotal = nullptr;
    switch (nEvent)
    {
    case 1:
        pTimers->tMark1 = tNow;
        break;
    case 2:
        pTimers->tStart = tNow;
        pTimers->bCounted7 = false;
        break;
    case 9:
        pTimers->tMark9 = tNow;
        break;
    case 3:
        pTotal = &pTimers->nTotal3;
        break;
    case 4:
        pTotal = &pTimers->nTotal4;
        break;
    case 5:
        pTotal = &pTimers->nTotal5;
        break;
    case 6:
        pTotal = &pTimers->nTotal6;
        break;
    case 7:
        if (!pTimers->bCounted7)
        {
            pTimers->bCounted7 = true;
            pTotal = &pTimers->nTotal7;
        }
        break;
    case 10:
        pTimers->nElapsed10 = ElapsedMicroseconds(tNow, pTimers->tStart10);
        break;
    }
    if (pTotal)
    {
        long long nElapsed = ElapsedMicroseconds(tNow, pTimers->tStart);
        if (nElapsed < 1)
            nElapsed = 1;
        *pTotal += nElapsed;
    }
    return tNow;
}
