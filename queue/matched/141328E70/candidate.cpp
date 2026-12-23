// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct State_141328E70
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

struct Owner_141328E70
{
    void* p00;
    State_141328E70* pState;
};

struct Text_141326770;
void sub_00000001413268F0(const Text_141326770* pSource, int* pValue);   // 0x00000001413268F0
struct Stats_141320D30;
void sub_0000000141320D30(const int* pValue, Stats_141320D30* pStats, int nMode);   // 0x0000000141320D30

// FILETIME to unix seconds, as in verified 14139F5E0 (milliseconds there).
__forceinline int NowSeconds_141328E70()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141D1CA40(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline int ReadValue_141328E70(void* pSource)
{
    int nValue = 0;
    sub_00000001413268F0((const Text_141326770*)pSource, &nValue);
    return nValue;
}

// 0x0000000141328E70
void sub_0000000141328E70(Owner_141328E70* pOwner, void* pSource)
{
    pOwner->pState->nValue = ReadValue_141328E70(pSource);
    State_141328E70* pState = pOwner->pState;
    sub_0000000141320D30((const int*)&pState->nValue, (Stats_141320D30*)pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_141328E70();
}
