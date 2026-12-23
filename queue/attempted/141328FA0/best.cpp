#include <atomic>
// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_141328FA0
{
    char pad00[0xAC];
    int nTimestamp;          // +0xAC
    std::atomic<int> nIndex;              // +0xB0
    char padB4[0x4];
    char aBuffer[0x68];      // +0xB8
    int nCount;              // +0x120
    char pad124[0x5C];
    std::atomic<unsigned long long> nValue; // +0x180
};

struct Owner_141328FA0
{
    void* p00;
    State_141328FA0* pState;
};

void sub_0000000141326770(void* pSource, unsigned long long* pValue);   // 0x0000000141326770
// iblis: differs this unit's own view of the types; same registers and sizes
// 0x14131FEE0, in the unit because link-time code generation knew which registers it leaves alone
namespace callee_14131FEE0
{
// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_14131FEE0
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

// 0x000000014131FEE0
static __declspec(noinline) void sub_000000014131FEE0(const unsigned long long* pSample, Stats_14131FEE0* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)*pSample, nMode);
}
}


// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
__forceinline int NowSeconds_141328FA0()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141D1CA40(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline unsigned long long ReadValue_141328FA0(void* pSource)
{
    unsigned long long nValue = 0;
    sub_0000000141326770(pSource, &nValue);
    return nValue;
}

// 0x0000000141328FA0
void sub_0000000141328FA0(Owner_141328FA0* pOwner_p, void* pSource_p)
{
    void* pSource = pSource_p;
    Owner_141328FA0* pOwner = pOwner_p;
    pOwner->pState->nValue.store(ReadValue_141328FA0(pSource));
    State_141328FA0* pState = pOwner->pState;
    callee_14131FEE0::sub_000000014131FEE0((const unsigned long long*)&pState->nValue, (callee_14131FEE0::Stats_14131FEE0*)pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex.store(-1, std::memory_order_relaxed);
    pOwner->pState->nTimestamp = NowSeconds_141328FA0();
}
