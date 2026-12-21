// Sets the scroll position, clamped to [0, count - visible pages].
void* sub_00000001400AF7B0();   // 0x00000001400AF7B0

struct State_1400AF9E0
{
    char pad0000[0x10];
    int nCount;                     // 0x10
    char pad0014[0xBC - 0x14];
    int nTotal;                     // 0xBC
    char pad00C0[0xE8 - 0xC0];
    int nPageSize;                  // 0xE8
    char pad00EC[0x1580 - 0xEC];
    int nPosition;                  // 0x1580
};

inline State_1400AF9E0* GetState_1400AF9E0()
{
    return (State_1400AF9E0*)sub_00000001400AF7B0();
}

__forceinline int GetPages_1400AF9E0()
{
    int nPageSize = GetState_1400AF9E0()->nPageSize;
    int nSpan = GetState_1400AF9E0()->nTotal - nPageSize;
    if (nSpan < 0)
        nSpan = 0;
    return nSpan / GetState_1400AF9E0()->nPageSize;
}

// The same count with the page size read into a local before the division.
__forceinline int GetPagesLocal_1400AF9E0()
{
    int nPageSize = GetState_1400AF9E0()->nPageSize;
    int nSpan = GetState_1400AF9E0()->nTotal - nPageSize;
    if (nSpan < 0)
        nSpan = 0;
    int nDivisor = GetState_1400AF9E0()->nPageSize;
    return nSpan / nDivisor;
}

// 0x00000001400AF9E0
void sub_00000001400AF9E0(int nPosition)
{
    State_1400AF9E0* pState = GetState_1400AF9E0();
    int nCount = pState->nCount;
    pState->nPosition = nPosition;
    if (GetPages_1400AF9E0() > nCount || pState->nPosition < 0)
    {
        pState->nPosition = 0;
        return;
    }
    if (pState->nPosition > nCount - GetPagesLocal_1400AF9E0())
    {
        int nNewCount = pState->nCount;
        pState->nPosition = nNewCount - GetPages_1400AF9E0();
    }
}
