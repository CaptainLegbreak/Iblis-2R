// 0x0000000140080280  enters a critical section, running the wait callback once the wait has lasted three seconds

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};

union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    long long nQuadPart;
};

struct D2CriticalSectionStrc;

struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;
};

extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(D2CriticalSectionStrc* pSection);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int dwMilliseconds);

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
typedef void (*WaitCallback_0000000141CF2418)();

extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
extern WaitCallback_0000000141CF2418 g_0000000141CF2418;   // 0x0000000141CF2418

static __forceinline unsigned long long GetSystemTimeNanoseconds(D2FileTimeStrc* pTime)
{
    g_0000000141C2D868(pTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = pTime->dwHighDateTime;
    tValue.dwLowPart = pTime->dwLowDateTime;
    unsigned long long nTime = tValue.nQuadPart - 116444736000000000ll;
    nTime *= 100;
    return nTime;
}

struct D2WaitTimerStrc
{
    unsigned long long nStart;

    __forceinline D2WaitTimerStrc(D2FileTimeStrc* pTime) : nStart(GetSystemTimeNanoseconds(pTime)) {}
    __forceinline long long GetElapsed(D2FileTimeStrc* pTime) const
    {
        return static_cast<long long>(GetSystemTimeNanoseconds(pTime) - nStart);
    }
};

// 0x0000000140080280
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock)
{
    D2WaitTimerStrc tTimer(&tTime);
    while (!TryEnterCriticalSection(tLock.pSection))
    {
        if (g_0000000141CF2418)
        {
            if (tTimer.GetElapsed(&tTime) >= 0xEE6B2800ll)
                g_0000000141CF2418();
            else
                Sleep(1);
        }
    }
}
