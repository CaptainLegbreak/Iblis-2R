// 0x0000000140090F10  enters a critical section, running the wait callback once the wait has lasted three seconds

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

typedef void (*GetSystemTimeFn_0000000141D1CA40)(D2FileTimeStrc*);
typedef void (*WaitCallback_0000000141DE1628)();

extern GetSystemTimeFn_0000000141D1CA40 g_0000000141D1CA40;   // 0x0000000141D1CA40
extern WaitCallback_0000000141DE1628 g_0000000141DE1628;   // 0x0000000141DE1628

static __forceinline unsigned long long GetSystemTimeNanoseconds(D2FileTimeStrc* pTime)
{
    g_0000000141D1CA40(pTime);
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

// 0x0000000140090F10
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock)
{
    D2WaitTimerStrc tTimer(&tTime);
    while (!TryEnterCriticalSection(tLock.pSection))
    {
        if (g_0000000141DE1628)
        {
            if (tTimer.GetElapsed(&tTime) >= 3001000000ll)
                g_0000000141DE1628();
            else
                Sleep(1);
        }
    }
}
