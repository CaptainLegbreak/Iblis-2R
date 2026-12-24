union LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER* pnCount);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);

// PopcornFX's timer.
struct Timer_1408B98C0
{
    double fSecondsPerTick;                 // 0x00
    unsigned long long nStart;              // 0x08
    double fPassed;                         // 0x10

    Timer_1408B98C0();   // 0x000000014078EBC0
    void Start();   // 0x000000014078EB90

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

// 0x000000014078EBC0
__declspec(noinline) Timer_1408B98C0::Timer_1408B98C0()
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

// 0x000000014078EB90
__declspec(noinline) void Timer_1408B98C0::Start()
{
    fPassed = 0;
    LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    nStart = tNow.QuadPart;
}

struct Task_1408B98C0
{
    virtual void Slot0();
    virtual bool IsDone();
};

struct Shared_00000001405A5060;
void sub_00000001408B9610(Shared_00000001405A5060* pContext);   // 0x00000001408B9610

struct Pool_1408B98C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void WaitFor(Task_1408B98C0* pTask);

    bool sub_00000001408B98C0(Task_1408B98C0* pTask, unsigned int nMilliseconds);
};

// Works on other tasks until this one is done or the time is up.
// 0x00000001408B98C0
bool Pool_1408B98C0::sub_00000001408B98C0(Task_1408B98C0* pTask, unsigned int nMilliseconds)
{
    if (nMilliseconds == 0xFFFFFFFF)
    {
        WaitFor(pTask);
        return true;
    }
    Timer_1408B98C0 tTimer;
    tTimer.Start();
    while (!pTask->IsDone())
    {
        if (tTimer.ReadMilliseconds() > static_cast<double>(nMilliseconds))
            return false;
        sub_00000001408B9610(reinterpret_cast<Shared_00000001405A5060*>(this));
    }
    return true;
}
