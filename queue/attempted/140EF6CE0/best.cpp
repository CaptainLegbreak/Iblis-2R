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

__forceinline unsigned long long Elapsed_140EF6CE0(unsigned long long nStart)
{
    long long nDelta = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    return nDelta >= 1 ? nDelta : 1;
}

// Waits for the given number of time-stamp ticks, pausing between reads.
__forceinline void DelayCycles_140EF6CE0(unsigned int nDelay)
{
    unsigned long long nStart = __rdtsc();
    unsigned long long nElapsed;
    do
    {
        nElapsed = Elapsed_140EF6CE0(nStart);
        if (nElapsed < nDelay)
            _mm_pause();
    } while (nElapsed < nDelay);
}

// Spins, then yields, then sleeps, the longer the wait has gone on.
struct SpinWait_140EF6CE0
{
    unsigned int nCounter;

    SpinWait_140EF6CE0() : nCounter(0) {}
    __forceinline void Wait()
    {
    unsigned int nCount = nCounter++;
    if (nCount < 8)
        _mm_pause();
    else if (nCount < 16)
        DelayCycles_140EF6CE0(nCount * 80);
    else if (nCount < 48)
        SwitchToThread();
    else
        Sleep(0);
    }
};
struct Lock_140EF6CE0
{
    char aSection[0x28];

    _RTL_CRITICAL_SECTION* Get() { return (_RTL_CRITICAL_SECTION*)aSection; }
    ~Lock_140EF6CE0() { DeleteCriticalSection(Get()); }
};

struct Item_140EF6CE0
{
    void* aData[17];

    ~Item_140EF6CE0() { sub_0000000140EDE2F0((sub_0000000140EDE2F0_Object*)this); }
};

// A fixed pool of 32 items guarded by a lock, with a count of the items that are free.
struct Pool_140EF6CE0
{
    void* p00;                              // 0x00
    Lock_140EF6CE0 tLock;                   // 0x08
    int nFree;                              // 0x30
    unsigned char aFreeList[32];          // 0x34
    Item_140EF6CE0 aItems[32];              // 0x58

    int GetFree()
    {
        EnterCriticalSection(tLock.Get());
        int n = nFree;
        LeaveCriticalSection(tLock.Get());
        return n;
    }

    ~Pool_140EF6CE0();
};

// Destructor: waits (with backoff) until every item is back in the pool, then destroys the items and the lock.
// 0x0000000140EF6CE0
Pool_140EF6CE0::~Pool_140EF6CE0()
{
    SpinWait_140EF6CE0 tSpin;
    while (GetFree() != 32)
        tSpin.Wait();
}
