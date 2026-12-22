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

struct sub_0000000140EDE2F0_Object;
void sub_0000000140EDE2F0(sub_0000000140EDE2F0_Object* pThis);   // 0x0000000140EDE2F0

__forceinline unsigned long long Elapsed_140EF6F20(unsigned long long nStart)
{
    long long nDelta = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    return nDelta >= 1 ? nDelta : 1;
}

// Waits for the given number of time-stamp ticks, pausing between reads.
__forceinline void DelayCycles_140EF6F20(unsigned int nDelay)
{
    const unsigned long long nLimit = nDelay;
    unsigned long long nStart = __rdtsc();
    unsigned long long nElapsed;
    do
    {
        nElapsed = Elapsed_140EF6F20(nStart);
        if (nElapsed < nLimit)
            _mm_pause();
    } while (nElapsed < nLimit);
}

// Spins, then yields, then sleeps, the longer the wait has gone on.
struct SpinWait_140EF6F20
{
    unsigned int nCounter;

    SpinWait_140EF6F20() : nCounter(0) {}
    __forceinline void Wait()
    {
    unsigned int nCount = nCounter++;
    if (nCount < 8)
        _mm_pause();
    else if (nCount < 16)
        DelayCycles_140EF6F20(nCount * 80);
    else if (nCount < 48)
        SwitchToThread();
    else
        Sleep(0);
    }
};
struct Lock_140EF6F20
{
    char aSection[0x28];

    _RTL_CRITICAL_SECTION* Get() { return (_RTL_CRITICAL_SECTION*)aSection; }
    ~Lock_140EF6F20() { DeleteCriticalSection(Get()); }
};

struct Guard_140EF6F20
{
    Lock_140EF6F20& tLock;
    Guard_140EF6F20(Lock_140EF6F20& t) : tLock(t) { EnterCriticalSection((&t)->Get()); }
    ~Guard_140EF6F20() { LeaveCriticalSection((&tLock)->Get()); }
};

struct Item_140EF6F20
{
    void* aData[23];

    ~Item_140EF6F20() { sub_0000000140EDE2F0((sub_0000000140EDE2F0_Object*)this); }
};

// A fixed pool of 64 items guarded by a lock, with a count of the items that are free.
struct Pool_140EF6F20
{
    void* p00;                              // 0x00
    Lock_140EF6F20 tLock;                   // 0x08
    int nFree;                              // 0x30
    unsigned char aFreeList[64];          // 0x34
    Item_140EF6F20 aItems[64];              // 0x78

    int GetFree()
    {
        Guard_140EF6F20 tGuard(tLock);
        return nFree;
    }

    ~Pool_140EF6F20();
};

// Destructor: waits (with backoff) until every item is back in the pool, then destroys the items and the lock.
// 0x0000000140EF6F20
Pool_140EF6F20::~Pool_140EF6F20()
{
    SpinWait_140EF6F20 tSpin;
    while (GetFree() != 64)
        tSpin.Wait();
}
