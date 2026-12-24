// Source by chat 2r-cl08 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct State_1412A20A0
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

struct Owner_1412A20A0
{
    void* p00;
    State_1412A20A0* pState;
};

struct View_140CBA580;
void sub_00000001412A1560(const View_140CBA580* pText, int* pSeconds);   // 0x00000001412A1560
struct Stats_14129A780;
void sub_000000014129A780(const int* pValue, Stats_14129A780* pStats, int nMode);   // 0x000000014129A780

// FILETIME to unix seconds, as in verified 141310780 (milliseconds there).
__forceinline int NowSeconds_1412A20A0()
{
    D2FileTimeStrc ft;
    D2LargeTimeStrc time;
    g_0000000141C2D868(&ft);
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    unsigned long long nanos = (time.qwValue - 0x19DB1DED53E8000ULL) * 100;
    return static_cast<int>(static_cast<long long>(nanos) / 1000000000);
}

__forceinline int ReadValue_1412A20A0(void* pSource)
{
    int nValue = 0;
    sub_00000001412A1560((const View_140CBA580*)pSource, &nValue);
    return nValue;
}

// 0x00000001412A20A0
void sub_00000001412A20A0(Owner_1412A20A0* pOwner, void* pSource)
{
    pOwner->pState->nValue = ReadValue_1412A20A0(pSource);
    State_1412A20A0* pState = pOwner->pState;
    sub_000000014129A780((const int*)&pState->nValue, (Stats_14129A780*)pState->aBuffer, pState->nCount);
    pOwner->pState->nIndex = -1;
    pOwner->pState->nTimestamp = NowSeconds_1412A20A0();
}
