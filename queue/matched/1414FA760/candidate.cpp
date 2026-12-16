struct TimePoint_1414FA760
{
    long long nNanoseconds;
};

struct Clock_1414FA760
{
    virtual void Slot0();
    virtual TimePoint_1414FA760 Now();
};

struct Timer_1414FA760
{
    char pad00[0x30];
    unsigned int dwFlags;           // 0x30
    char pad34[0x50 - 0x34];
    unsigned long long nNextTick;   // 0x50
    char pad58[0x70 - 0x58];
    int nPeriodSeconds;             // 0x70
};

struct Scheduler_1414FA760
{
    char pad00[0x18];
    Clock_1414FA760* pClock;        // 0x18
    char pad20[0x38 - 0x20];
    Timer_1414FA760* pTimer;        // 0x38
};

// 0x00000001414FA760
void sub_00000001414FA760(Scheduler_1414FA760* pThis, long long nNowMs)
{
    Timer_1414FA760* pTimer = pThis->pTimer;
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
