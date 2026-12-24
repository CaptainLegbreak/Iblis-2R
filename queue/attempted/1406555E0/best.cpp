typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Timer_1406555E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Reset();
    virtual void SetRunning(bool bRunning);
};

struct Owner_1406555E0
{
    char aPad000[0xA8];
    unsigned __int64 nStartTime;            // 0xA8
    bool bStarted;                          // 0xB0
    char aPadB1[0x330 - 0xB1];
    Timer_1406555E0 tTimer;                 // 0x330

    void SetRunning(bool bRunning);
};

// Resets the timer and starts or stops it; starting also records the start time (in nanoseconds) and sets the
// started flag, stopping clears it.
// 0x00000001406555E0
void Owner_1406555E0::SetRunning(bool bRunning)
{
    tTimer.Reset();
    tTimer.SetRunning(bRunning);
    if (bRunning)
    {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141C2D860();
        nStartTime = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        if (!bStarted)
            bStarted = true;
    }
    else
        bStarted = false;
}
