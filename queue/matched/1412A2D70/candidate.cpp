// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct State_1412A2D70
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

struct Owner_1412A2D70
{
    void* p00;
    State_1412A2D70* pState;
};

int sub_0000000140B4AB70(const char** ppText);   // 0x0000000140B4AB70
// 0x141299D70, in the unit because link-time code generation knew which registers it leaves alone
namespace callee_141299D70
{
// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141299D70
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// 0x0000000141299D70
static __declspec(noinline) void sub_0000000141299D70(const unsigned char* pSample, Stats_141299D70* pStats, int nMode)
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

// FILETIME to unix seconds, as in verified 141310780 (milliseconds there).
__forceinline int NowSeconds_1412A2D70()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141C2D868(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

// 0x00000001412A2D70
void sub_00000001412A2D70(Owner_1412A2D70* pOwner, const char** pSource)
{
    pOwner->pState->bValue = (unsigned char)sub_0000000140B4AB70(pSource);
    State_1412A2D70* pState = pOwner->pState;
    callee_141299D70::sub_0000000141299D70(&pState->bValue, (callee_141299D70::Stats_141299D70*)pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_1412A2D70();
}
