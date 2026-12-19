// Milliseconds left before a timeout: the limit is the shorter of the two configured timeouts that apply (the second
// only when bWaiting), or five minutes when bWaiting and neither is set; elapsed time is measured from one of two
// stored start times to now (or the time passed in). Returns -1 in place of exactly 0.
union _LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern bool g_0000000142623140;   // 0x0000000142623140
extern long long g_0000000142623138;   // 0x0000000142623138

struct TimeVal_140B81300
{
    long long nSeconds;                     // 0x00
    int nMicroseconds;                      // 0x08
};

__forceinline TimeVal_140B81300 GetNow_140B81300()
{
    TimeVal_140B81300 now;
    if (g_0000000142623140)
    {
        long long nCounter;
        QueryPerformanceCounter(reinterpret_cast<_LARGE_INTEGER*>(&nCounter));
        now.nSeconds = nCounter / g_0000000142623138;
        now.nMicroseconds = (int)((nCounter % g_0000000142623138) * 1000000 / g_0000000142623138);
    }
    else
    {
        unsigned long nTicks = GetTickCount();
        now.nSeconds = nTicks / 1000;
        now.nMicroseconds = (nTicks % 1000) * 1000;
    }
    return now;
}

__forceinline long long DiffMilliseconds_140B81300(TimeVal_140B81300 a, TimeVal_140B81300 b)
{
    long long nSeconds = a.nSeconds - b.nSeconds;
    if (nSeconds >= 0x7FFFFFFFFFFFFFFFll / 1000)
        return 0x7FFFFFFFFFFFFFFFll;
    if (nSeconds <= (-0x7FFFFFFFFFFFFFFFll - 1) / 1000)
        return -0x7FFFFFFFFFFFFFFFll - 1;
    return nSeconds * 1000 + (a.nMicroseconds - b.nMicroseconds) / 1000;
}

struct Session_140B81300
{
    unsigned char pad000[0x2F8];
    int nTimeout;                           // 0x2F8
    int nWaitTimeout;                       // 0x2FC
    unsigned char pad300[0xBC8 - 0x300];
    TimeVal_140B81300 waitStart;            // 0xBC8
    TimeVal_140B81300 start;                // 0xBD8
};

// 0x0000000140B81300
long long sub_0000000140B81300(Session_140B81300* pThis, const TimeVal_140B81300* pNow, bool bWaiting)
{
    long long nLimit = bWaiting ? 300000 : 0;
    int nTimeout = pThis->nTimeout;
    unsigned nWhich = nTimeout > 0 ? 1u : 0u;
    nWhich |= (bWaiting && pThis->nWaitTimeout > 0) ? 2u : 0u;
    switch (nWhich)
    {
    case 1:
        nLimit = nTimeout;
        break;
    case 2:
        nLimit = pThis->nWaitTimeout;
        break;
    case 3:
        nLimit = nTimeout < pThis->nWaitTimeout ? nTimeout : pThis->nWaitTimeout;
        break;
    default:
        if (!bWaiting)
            return 0;
        break;
    }

    TimeVal_140B81300 current;
    if (!pNow)
    {
        current = GetNow_140B81300();
        pNow = &current;
    }
    const TimeVal_140B81300 now = *pNow;
    long long nElapsed;
    if (bWaiting)
        nElapsed = DiffMilliseconds_140B81300(now, pThis->waitStart);
    else
        nElapsed = DiffMilliseconds_140B81300(now, pThis->start);
    long long nLeft = nLimit - nElapsed;
    if (nLeft == 0)
        return -1;
    return nLeft;
}
