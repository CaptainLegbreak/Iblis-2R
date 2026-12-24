// Sets the scroll position, clamped to [0, count - visible pages].
void* sub_000000014009E9A0();   // 0x000000014009E9A0

struct State_14009EBD0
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

inline State_14009EBD0* GetState_14009EBD0()
{
    return (State_14009EBD0*)sub_000000014009E9A0();
}

__forceinline int GetPages_14009EBD0()
{
    int nPageSize = GetState_14009EBD0()->nPageSize;
    int nSpan = GetState_14009EBD0()->nTotal - nPageSize;
    if (nSpan < 0)
        nSpan = 0;
    return nSpan / GetState_14009EBD0()->nPageSize;
}

// The same count with the page size read into a local before the division.
__forceinline int GetPagesLocal_14009EBD0()
{
    int nPageSize = GetState_14009EBD0()->nPageSize;
    int nSpan = GetState_14009EBD0()->nTotal - nPageSize;
    if (nSpan < 0)
        nSpan = 0;
    int nDivisor = GetState_14009EBD0()->nPageSize;
    return nSpan / nDivisor;
}

// 0x000000014009EBD0
void sub_000000014009EBD0(int nPosition)
{
    State_14009EBD0* pState = GetState_14009EBD0();
    int nCount = pState->nCount;
    pState->nPosition = nPosition;
    if (GetPages_14009EBD0() > nCount || pState->nPosition < 0)
    {
        pState->nPosition = 0;
        return;
    }
    if (pState->nPosition > nCount - GetPagesLocal_14009EBD0())
    {
        int nNewCount = pState->nCount;
        pState->nPosition = nNewCount - GetPages_14009EBD0();
    }
}
