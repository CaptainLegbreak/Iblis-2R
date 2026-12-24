
// 0x14129A2B0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14129A2B0 {
// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_14129A2B0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// The fold itself, over the record's four values.
inline void Accumulate(double* pAverage, double* pMin, double* pMax, double* pTotal, double dValue, int nMode)
{
    if (*pAverage == 0.0)
        *pAverage = dValue;
    else
        *pAverage = (*pAverage + dValue) * 0.5;
    if (*pMin > dValue || *pMin == 0.0)
        *pMin = dValue;
    if (dValue > *pMax)
        *pMax = dValue;
    double dTotal = *pTotal;
    if (nMode != 1)
        dValue = 1.0;
    *pTotal = dTotal + dValue;
}

// 0x000000014129A2B0
static __declspec(noinline) void sub_000000014129A2B0(const unsigned int* pSample, Stats_14129A2B0* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)*pSample, nMode);
}
}
// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct State_1412A2B20
{
    char pad00[0xAC];
    int nTimestamp;          // +0xAC
    int nIndex;              // +0xB0
    char padB4[0x4];
    char aBuffer[0x68];      // +0xB8
    int nCount;              // +0x120
    char pad124[0x58];
    int nValue;              // +0x17C
};

struct Owner_1412A2B20
{
    void* p00;
    State_1412A2B20* pState;
};

void sub_00000001412A0280(void* pSource, int* pValue);   // 0x00000001412A0280
// iblis: differs the same function, seen through the types this unit names
__forceinline void call_14129A2B0(int* a0, void* a1, int a2) { callee_14129A2B0::sub_000000014129A2B0((const unsigned int*)a0, (callee_14129A2B0::Stats_14129A2B0*)a1, a2); }

// FILETIME to unix seconds, as in verified 141310780 (milliseconds there).
__forceinline int NowSeconds_1412A2B20()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141C2D868(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline int ReadValue_1412A2B20(void* pSource)
{
    int nValue = 0;
    sub_00000001412A0280(pSource, &nValue);
    return nValue;
}

// 0x00000001412A2B20
void sub_00000001412A2B20(Owner_1412A2B20* pOwner, void* pSource)
{
    pOwner->pState->nValue = ReadValue_1412A2B20(pSource);
    State_1412A2B20* pState = pOwner->pState;
    call_14129A2B0(&pState->nValue, pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_1412A2B20();
}
