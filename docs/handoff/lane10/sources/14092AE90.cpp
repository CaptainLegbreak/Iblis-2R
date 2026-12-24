union LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER* pnCount);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);

// PopcornFX's timer.
struct Timer_14092AE90
{
    double fSecondsPerTick;                 // 0x00
    unsigned long long nStart;              // 0x08
    double fPassed;                         // 0x10

    Timer_14092AE90();   // 0x00000001407FFCE0
    void Start();   // 0x00000001407FFCB0

    double Read() const
    {
        LARGE_INTEGER tNow;
        QueryPerformanceCounter(&tNow);
        unsigned long long nNow = tNow.QuadPart;
        if (nStart >= nNow)
            nNow = nStart + 1;
        return static_cast<double>(nNow - nStart) * fSecondsPerTick + fPassed;
    }
    double ReadMilliseconds() const { return Read() * 1000.0; }
};

// 0x00000001407FFCE0
__declspec(noinline) Timer_14092AE90::Timer_14092AE90()
{
    LARGE_INTEGER tFrequency;
    QueryPerformanceFrequency(&tFrequency);
    if (tFrequency.QuadPart)
        fSecondsPerTick = 1.0 / (double)(unsigned long long)tFrequency.QuadPart;
    else
        fSecondsPerTick = 1e-06;
    nStart = 0;
    fPassed = 0;
}

// 0x00000001407FFCB0
__declspec(noinline) void Timer_14092AE90::Start()
{
    fPassed = 0;
    LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    nStart = tNow.QuadPart;
}

struct Task_14092AE90
{
    virtual void Slot0();
    virtual bool IsDone();
};

struct Shared_0000000140614050;
void sub_000000014092ABE0(Shared_0000000140614050* pContext);   // 0x000000014092ABE0

struct Pool_14092AE90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void WaitFor(Task_14092AE90* pTask);

    bool sub_000000014092AE90(Task_14092AE90* pTask, unsigned int nMilliseconds);
};

// Works on other tasks until this one is done or the time is up.
// 0x000000014092AE90
bool Pool_14092AE90::sub_000000014092AE90(Task_14092AE90* pTask, unsigned int nMilliseconds)
{
    if (nMilliseconds == 0xFFFFFFFF)
    {
        WaitFor(pTask);
        return true;
    }
    Timer_14092AE90 tTimer;
    tTimer.Start();
    while (!pTask->IsDone())
    {
        if (tTimer.ReadMilliseconds() > static_cast<double>(nMilliseconds))
            return false;
        sub_000000014092ABE0(reinterpret_cast<Shared_0000000140614050*>(this));
    }
    return true;
}
