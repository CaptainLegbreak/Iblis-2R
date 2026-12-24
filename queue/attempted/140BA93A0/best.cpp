#include <intrin.h>

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct RefCount_140BA93A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_140BA93A0(RefCount_140BA93A0* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct WeakRef_140BA93A0
{
    void* pObject;
    RefCount_140BA93A0* pRep;
};

// A timer entry: a strong reference to its target (locked from a weak one), the delay and the deadline.
struct Timer_140BA93A0
{
    void* pObject;                          // 0x00
    RefCount_140BA93A0* pRep;               // 0x08
    unsigned long long nDelay;              // 0x10
    unsigned long long nDeadline;           // 0x18

    ~Timer_140BA93A0()
    {
        if (pRep)
        {
            if (_InterlockedDecrement(&pRep->nUses) == 0)
            {
                pRep->Destroy();
                if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct InsertResult_140BA93A0
{
    void* pTree;
    void* pNode;
    bool bInserted;
};

struct Timers_140BA93A0;
struct TimerOrder_140BA93A0;
void sub_0000000140BAC590(Timers_140BA93A0* pTimers, InsertResult_140BA93A0* pResult, TimerOrder_140BA93A0* pOrder, Timer_140BA93A0* pTimer);   // 0x0000000140BAC590

struct Scheduler_140BA93A0
{
    char pad0[0xEEF8];
    char aTimers[0x20];                     // 0xEEF8
    char aOrder[0x8];                       // 0xEF18

    void Schedule(unsigned long long nDelay, const WeakRef_140BA93A0& tTarget);
};

// Schedules the target to fire after the delay, if it is still alive.
// 0x0000000140BA93A0
void Scheduler_140BA93A0::Schedule(unsigned long long nDelay, const WeakRef_140BA93A0& tTarget)
{
    unsigned long long nNow = TIME_GetNanoseconds();
    Timer_140BA93A0 tTimer;
    tTimer.pRep = tTarget.pRep;
    unsigned long long nDeadline = nDelay + nNow;
    tTimer.pObject = tTarget.pObject;
    if (tTimer.pRep && !IncrementIfNonZero_140BA93A0(tTimer.pRep))
        tTimer.pObject = nullptr;
    tTimer.nDeadline = nDeadline;
    tTimer.nDelay = nDelay;
    InsertResult_140BA93A0 tResult;
    sub_0000000140BAC590((Timers_140BA93A0*)aTimers, &tResult, (TimerOrder_140BA93A0*)aOrder, &tTimer);
}
