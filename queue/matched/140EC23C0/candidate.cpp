extern "C" void _mm_pause();
extern "C" unsigned long long __rdtsc();
#pragma intrinsic(_mm_pause, __rdtsc)
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern unsigned int g_0000000141CFAEF0; // 0x0000000141CFAEF0

struct sub_0000000140E5A020_Object;
void sub_0000000140E5A020(sub_0000000140E5A020_Object* pThis);   // 0x0000000140E5A020

// The cycles since nStart, at least one.
__forceinline long long Elapsed_140EC23C0(unsigned long long nStart)
{
    long long nElapsed = (long long)(__rdtsc() - g_0000000141CFAEF0 - nStart);
    long long nLeast = 1;
    if (nElapsed >= nLeast)
        nLeast = nElapsed;
    return nLeast;
}

// Waits a little longer on every failed attempt: a pause, a timed spin, the rest of the time slice, a sleep.
__forceinline void Backoff_140EC23C0(int& nAttempts)
{
    int nAttempt = nAttempts++;
    if ((unsigned int)nAttempt < 8)
        _mm_pause();
    else if ((unsigned int)nAttempt < 16)
    {
        unsigned int nCycles = nAttempt * 80;
        unsigned long long nStart = __rdtsc();
        while ((unsigned long long)Elapsed_140EC23C0(nStart) < nCycles)
            _mm_pause();
    }
    else if ((unsigned int)nAttempt < 48)
        SwitchToThread();
    else
        Sleep(0);
}
struct SpinWait_140EC23C0
{
    int nCounter;

    SpinWait_140EC23C0() : nCounter(0) {}
    __forceinline void Wait() { Backoff_140EC23C0(nCounter); }
};
struct Lock_140EC23C0
{
    char aSection[0x28];

    _RTL_CRITICAL_SECTION* Get() { return (_RTL_CRITICAL_SECTION*)aSection; }
    void Enter() { EnterCriticalSection(Get()); }
    __forceinline void Leave() { LeaveCriticalSection(Get()); }
    ~Lock_140EC23C0() { DeleteCriticalSection(Get()); }
};
struct ScopedLock_140EC23C0
{
    Lock_140EC23C0* pLock;

    __forceinline ScopedLock_140EC23C0(Lock_140EC23C0& t) : pLock(&t) { pLock->Enter(); }
    __forceinline ~ScopedLock_140EC23C0() { pLock->Leave(); }
};
struct Item_140EC23C0
{
    void* aData[20];

    ~Item_140EC23C0() { sub_0000000140E5A020((sub_0000000140E5A020_Object*)this); }
};

// A fixed pool of 128 items guarded by a lock, with a count of the items that are free.
struct Pool_140EC23C0
{
    void* p00;                              // 0x00
    Lock_140EC23C0 tLock;                   // 0x08
    int nFree;                              // 0x30
    unsigned char aFree[128];              // 0x34
    Item_140EC23C0 aItems[128];              // 0xB8

    int GetFree()
    {
        ScopedLock_140EC23C0 tGuard(tLock);
        return nFree;
    }

    __forceinline void WaitUntilFree()
    {
        int nAttempts = 0;
        while (GetFree() != 128)
            Backoff_140EC23C0(nAttempts);
    }

    ~Pool_140EC23C0();
};

// Destructor: waits (with backoff) until every item is back in the pool, then destroys the items and the lock.
// 0x0000000140EC23C0
Pool_140EC23C0::~Pool_140EC23C0()
{
    WaitUntilFree();
}
