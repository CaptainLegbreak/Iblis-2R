struct TimePoint_14146C130
{
    long long nNanoseconds;
};

struct Clock_14146C130
{
    virtual void Slot0();
    virtual TimePoint_14146C130 Now();
};

struct Timer_14146C130
{
    char pad00[0x30];
    unsigned int dwFlags;           // 0x30
    char pad34[0x50 - 0x34];
    unsigned long long nNextTick;   // 0x50
    char pad58[0x70 - 0x58];
    int nPeriodSeconds;             // 0x70
};

struct Scheduler_14146C130
{
    char pad00[0x18];
    Clock_14146C130* pClock;        // 0x18
    char pad20[0x38 - 0x20];
    Timer_14146C130* pTimer;        // 0x38
};

// 0x000000014146C130
void sub_000000014146C130(Scheduler_14146C130* pThis, long long nNowMs)
{
    Timer_14146C130* pTimer = pThis->pTimer;
    int nPeriodSeconds = pTimer->nPeriodSeconds;
    if (!nNowMs)
    {
        nNowMs = pThis->pClock->Now().nNanoseconds / 1000000;
    }
    pTimer->dwFlags |= 2;
    unsigned int nPeriodMs = nPeriodSeconds * 1000;
    unsigned long long nNext = nPeriodMs + nNowMs;
    pTimer->nNextTick = nNext - nNext % nPeriodMs;
}
