
// 0x141320860's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_141320860 {
// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141320860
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

// 0x0000000141320860
static __declspec(noinline) void sub_0000000141320860(const unsigned int* pSample, Stats_141320860* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)*pSample, nMode);
}
}
// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_1413290D0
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

struct Owner_1413290D0
{
    void* p00;
    State_1413290D0* pState;
};

void sub_0000000141326830(void* pSource, int* pValue);   // 0x0000000141326830
// iblis: differs the same function, seen through the types this unit names
__forceinline void call_141320860(int* a0, void* a1, int a2) { callee_141320860::sub_0000000141320860((const unsigned int*)a0, (callee_141320860::Stats_141320860*)a1, a2); }

// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
__forceinline int NowSeconds_1413290D0()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141D1CA40(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline int ReadValue_1413290D0(void* pSource)
{
    int nValue = 0;
    sub_0000000141326830(pSource, &nValue);
    return nValue;
}

// 0x00000001413290D0
void sub_00000001413290D0(Owner_1413290D0* pOwner, void* pSource)
{
    pOwner->pState->nValue = ReadValue_1413290D0(pSource);
    State_1413290D0* pState = pOwner->pState;
    call_141320860(&pState->nValue, pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_1413290D0();
}
