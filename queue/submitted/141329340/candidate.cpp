// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_141329340
{
    char pad00[0xAC];
    int nTimestamp;          // +0xAC
    int nIndex;              // +0xB0
    char padB4[0x4];
    char aBuffer[0x68];      // +0xB8
    int nCount;              // +0x120
    char pad124[0x55];
    unsigned char bValue;    // +0x179
};

struct Owner_141329340
{
    void* p00;
    State_141329340* pState;
};

int sub_0000000140BC4EB0(const char** ppText);   // 0x0000000140BC4EB0
// 0x141320320, in the unit because link-time code generation knew which registers it leaves alone
namespace callee_141320320
{
// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141320320
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// 0x0000000141320320
static __declspec(noinline) void sub_0000000141320320(const unsigned char* pSample, Stats_141320320* pStats, int nMode)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
            double dValue = (double)*pSample;
            if (pStats->dAverage == 0.0)
                pStats->dAverage = dValue;
            else
                pStats->dAverage = (pStats->dAverage + dValue) * 0.5;
            if (pStats->dMin > dValue || pStats->dMin == 0.0)
                pStats->dMin = dValue;
            if (dValue > pStats->dMax)
                pStats->dMax = dValue;
            double dTotal = pStats->dTotal;
            if (nMode != 1)
                dValue = 1.0;
            pStats->dTotal = dTotal + dValue;
    }();
}
}

// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
__forceinline int NowSeconds_141329340()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141D1CA40(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

// 0x0000000141329340
void sub_0000000141329340(Owner_141329340* pOwner, const char** pSource)
{
    pOwner->pState->bValue = (unsigned char)sub_0000000140BC4EB0(pSource);
    State_141329340* pState = pOwner->pState;
    callee_141320320::sub_0000000141320320(&pState->bValue, (callee_141320320::Stats_141320320*)pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_141329340();
}
