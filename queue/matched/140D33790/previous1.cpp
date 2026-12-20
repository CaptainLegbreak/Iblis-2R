struct Member_140D326D0
{
    void* aData[0x78 / 8];

    Member_140D326D0(const Member_140D326D0& other);   // 0x0000000140D326D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179D950[];   // 0x000000014179D950

struct OptionalInt_140D33790
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};

struct Callable_140D33790
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    bool bFirst;                            // 0x18
    bool bSecond;                           // 0x19
    char unk0x1A[0x1C - 0x1A];
    OptionalInt_140D33790 tOptional;        // 0x1C
    char unk0x24[0x28 - 0x24];
    Member_140D326D0 tMember;               // 0x28
    bool bThird;                            // 0xA0
    char unk0xA1[0xB0 - 0xA1];
    unsigned long long nTail;               // 0xB0
};

__forceinline void CopyOptional_140D33790(OptionalInt_140D33790* pTo, const OptionalInt_140D33790* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        pTo->nValue = pFrom->nValue;
}

// Copies the callable into pWhere: two pointers, two flags, an optional value, the member, a flag and a tail value.
// 0x0000000140D33790
Callable_140D33790* sub_0000000140D33790(const Callable_140D33790* pThis, Callable_140D33790* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->pOwner = pThis->pOwner;
    pWhere->bFirst = pThis->bFirst;
    pWhere->bSecond = pThis->bSecond;
    CopyOptional_140D33790(&pWhere->tOptional, &pThis->tOptional);
    new (&pWhere->tMember) Member_140D326D0(pThis->tMember);
    pWhere->bThird = pThis->bThird;
    pWhere->nTail = pThis->nTail;
    pWhere->pVtbl = g_000000014179D950;
    return pWhere;
}
