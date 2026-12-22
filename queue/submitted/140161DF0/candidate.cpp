extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern _RTL_SRWLOCK g_0000000141E128B0;   // 0x0000000141E128B0

// A timed value that advances to a given time.
struct Timed_140161DF0
{
    virtual void Update(unsigned long long nNow);
    char pad08[0x30 - 0x08];
};

struct Timer_1401E2840;
void sub_00000001401E2840(Timer_1401E2840* pTimer, unsigned long long nNow);   // 0x00000001401E2840

struct Entry_140161DF0
{
    char pad00[0x38];
    Timed_140161DF0 tFirst;                 // 0x38
    Timed_140161DF0 tSecond;                // 0x68 (+0x70 is its vtable after the pad)
    char pad98[0x1C8 - 0x98];
};

struct Set_140161DF0
{
    char aEntries[8][0x1C8];
};

// Advances every timed value of the eight entries to the current time, under the shared lock.
// 0x0000000140161DF0
void sub_0000000140161DF0(Set_140161DF0* pSet)
{
    if (!g_0000000141EBE4B7)
        return;
    AcquireSRWLockExclusive(&g_0000000141E128B0);
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nNow { unsigned long long value; };
    Holder_nNow t_nNow;
    t_nNow.value = TIME_GetNanoseconds();
    char* pEnd = pSet->aEntries[8];
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    for (char* pEntry = pSet->aEntries[0]; pEntry != pEnd; pEntry += 0x1C8)
    {
        reinterpret_cast<Timed_140161DF0*>(pEntry + 0x38)->Update(t_nNow.value);
        reinterpret_cast<Timed_140161DF0*>(pEntry + 0x70)->Update(t_nNow.value);
        reinterpret_cast<Timed_140161DF0*>(pEntry + 0xA0)->Update(t_nNow.value);
        reinterpret_cast<Timed_140161DF0*>(pEntry + 0xD0)->Update(t_nNow.value);
        sub_00000001401E2840(reinterpret_cast<Timer_1401E2840*>(pEntry + 0x100), t_nNow.value);
    }
    ReleaseSRWLockExclusive(&g_0000000141E128B0);
}
