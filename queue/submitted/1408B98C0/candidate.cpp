union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
struct sub_000000014078EB90Strc;
// non-original: noalias, the original keeps what it knows of the clock over the call
__declspec(noalias) void sub_000000014078EB90(sub_000000014078EB90Strc* p);   // 0x000000014078EB90
struct Timer_1408B98C0
{
    double fSecondsPerTick;                 // 0x00
    unsigned long long nStart;              // 0x08
    double fElapsed;                        // 0x10

    // non-original: noalias, as above
    __declspec(noalias) Timer_1408B98C0();   // 0x000000014078EBC0

    double GetMs() const { const double f = GetSeconds(); return f * 0.001; }
    bool IsOver(unsigned int n) const { return GetMs() > n; }
    double GetSeconds() const
    {
        _LARGE_INTEGER li;
        QueryPerformanceCounter(&li);
        unsigned long long nNow = li.QuadPart;
        if (nStart >= nNow)
            nNow = nStart + 1;
        return (nNow - nStart) * fSecondsPerTick + fElapsed;
    }
};
struct ICondition
{
    virtual void Slot0();
    virtual bool IsDone();
};
void Update(void* pThis);   // 0x00000001408B9610
struct Queue_1408B98C0
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5();
    virtual void Wait(ICondition* pCondition);
};

inline bool Work(Queue_1408B98C0* pThis, ICondition* pCondition, unsigned int nMilliseconds)
{
    Timer_1408B98C0 tTimer;
    sub_000000014078EB90(reinterpret_cast<sub_000000014078EB90Strc*>(&tTimer));
    while (!pCondition->IsDone()) { if (tTimer.IsOver(nMilliseconds)) return false; Update(pThis); } return true;
}

// Works until the condition holds; false when that takes longer than the milliseconds given.
// 0x00000001408B98C0
bool sub_00000001408B98C0(Queue_1408B98C0* pThis, ICondition* pCondition, unsigned int nMilliseconds)
{
    if (nMilliseconds == 0xFFFFFFFF) { pThis->Wait(pCondition); return true; } return Work(pThis, pCondition, nMilliseconds);
}
