extern "C" void _mm_pause();
extern "C" unsigned long long __rdtsc();
#pragma intrinsic(_mm_pause, __rdtsc)
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern unsigned int g_0000000141DEA100; // 0x0000000141DEA100

struct sub_0000000140EDE7B0_Object;
void sub_0000000140EDE7B0(sub_0000000140EDE7B0_Object* pThis);   // 0x0000000140EDE7B0

__forceinline unsigned long long Elapsed_140EF65E0(unsigned long long nStart)
{
    long long nDelta = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    return nDelta >= 1 ? nDelta : 1;
}

// Waits for the given number of time-stamp ticks, pausing between reads.
__forceinline void DelayCycles_140EF65E0(unsigned int nDelay)
{
    unsigned long long nStart = __rdtsc();
    unsigned long long nElapsed;
    do
    {
        nElapsed = Elapsed_140EF65E0(nStart);
        if (nElapsed < nDelay)
            _mm_pause();
    } while (nElapsed < nDelay);
}

// Spins, then yields, then sleeps, the longer the wait has gone on.
struct SpinWait_140EF65E0
{
    unsigned int nCounter;

    SpinWait_140EF65E0() : nCounter(0) {}
    __forceinline void Wait()
    {
    unsigned int nCount = nCounter++;
    if (nCount < 8)
        _mm_pause();
    else if (nCount < 16)
        DelayCycles_140EF65E0(nCount * 80);
    else if (nCount < 48)
        SwitchToThread();
    else
        Sleep(0);
    }
};
struct Lock_140EF65E0
{
    char aSection[0x28];

    _RTL_CRITICAL_SECTION* Get() { return (_RTL_CRITICAL_SECTION*)aSection; }
    ~Lock_140EF65E0() { DeleteCriticalSection(Get()); }
};

struct Item_140EF65E0
{
    void* aData[16];

    ~Item_140EF65E0() { sub_0000000140EDE7B0((sub_0000000140EDE7B0_Object*)this); }
};

// A fixed pool of 16 items guarded by a lock, with a count of the items that are free.
struct Pool_140EF65E0
{
    void* p00;                              // 0x00
    Lock_140EF65E0 tLock;                   // 0x08
    int nFree;                              // 0x30
    char pad34[0x14];
    Item_140EF65E0 aItems[16];              // 0x48

    int GetFree()
    {
        EnterCriticalSection(tLock.Get());
        int n = nFree;
        LeaveCriticalSection(tLock.Get());
        return n;
    }

    ~Pool_140EF65E0();
};

// Destructor: waits (with backoff) until every item is back in the pool, then destroys the items and the lock.
// 0x0000000140EF65E0
Pool_140EF65E0::~Pool_140EF65E0()
{
    SpinWait_140EF65E0 tSpin;
    while (GetFree() != 16)
        tSpin.Wait();
}
