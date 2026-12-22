#include <atomic>
// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_141328B60
{
    char pad00[0xAC];
    int nTimestamp;          // +0xAC
    std::atomic<int> nIndex;              // +0xB0
    char padB4[0x4];
    char aBuffer[0x68];      // +0xB8
    int nCount;              // +0x120
    char pad124[0x55];
    bool nValue;              // +0x179
};

struct Owner_141328B60
{
    void* p00;
    State_141328B60* pState;
};

void sub_000000014131ED70(void* pSource, bool* pValue);   // 0x000000014131ED70
void sub_0000000141320320(bool* pValue, void* pBuffer, int nCount);   // 0x0000000141320320

// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
__forceinline int NowSeconds_141328B60()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141D1CA40(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline bool ReadValue_141328B60(void* pSource)
{
    bool nValue = false;
    sub_000000014131ED70(pSource, &nValue);
    return nValue;
}

// 0x0000000141328B60
void sub_0000000141328B60(Owner_141328B60* pOwner, void* pSource)
{
    pOwner->pState->nValue = ReadValue_141328B60(pSource);
    State_141328B60* pState = pOwner->pState;
    sub_0000000141320320(&pState->nValue, pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex .store(-1, std::memory_order_relaxed); std::atomic_signal_fence(std::memory_order_seq_cst);
    pOwner->pState->nTimestamp = NowSeconds_141328B60();
}
