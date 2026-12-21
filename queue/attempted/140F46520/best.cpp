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

struct sub_0000000140FA0020_Object;
void sub_0000000140FA0020(sub_0000000140FA0020_Object* pThis);   // 0x0000000140FA0020

__forceinline unsigned long long Elapsed_140F46520(unsigned long long nStart)
{
    long long nDelta = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    return nDelta >= 1 ? nDelta : 1;
}

// Waits for the given number of time-stamp ticks, pausing between reads.
__forceinline void DelayCycles_140F46520(unsigned int nDelay)
{
    unsigned long long nStart = __rdtsc();
    unsigned long long nElapsed;
    do
    {
        nElapsed = Elapsed_140F46520(nStart);
        if (nElapsed < nDelay)
            _mm_pause();
    } while (nElapsed < nDelay);
}

// Spins, then yields, then sleeps, the longer the wait has gone on.
struct SpinWait_140F46520
{
    unsigned int nCounter;

    SpinWait_140F46520() : nCounter(0) {}
    __forceinline void Wait()
    {
    unsigned int nCount = nCounter++;
    if (nCount < 8)
        _mm_pause();
    else if (nCount < 16)
        DelayCycles_140F46520(nCount * 80);
    else if (nCount < 48)
        SwitchToThread();
    else
        Sleep(0);
    }
};
struct Lock_140F46520
{
    char aSection[0x28];

    _RTL_CRITICAL_SECTION* Get() { return (_RTL_CRITICAL_SECTION*)aSection; }
    ~Lock_140F46520() { DeleteCriticalSection(Get()); }
};

struct Item_140F46520
{
    void* aData[21];

    ~Item_140F46520() { sub_0000000140FA0020((sub_0000000140FA0020_Object*)this); }
};

// A fixed pool of 128 items guarded by a lock, with a count of the items that are free.
struct Pool_140F46520
{
    void* p00;                              // 0x00
    Lock_140F46520 tLock;                   // 0x08
    int nFree;                              // 0x30
    unsigned char aFreeList[128];          // 0x34
    Item_140F46520 aItems[128];              // 0xB8

    int GetFree()
    {
        EnterCriticalSection(tLock.Get());
        int n = nFree;
        LeaveCriticalSection(tLock.Get());
        return n;
    }

    ~Pool_140F46520();
};

// Destructor: waits (with backoff) until every item is back in the pool, then destroys the items and the lock.
// 0x0000000140F46520
Pool_140F46520::~Pool_140F46520()
{
    SpinWait_140F46520 tSpin;
    while (GetFree() != 128)
        tSpin.Wait();
}
