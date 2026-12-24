// The virtual copy of a callable holding two values and a shared counted block: base vtable, members, one more reference, derived vtable.
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141730A98[];   // 0x0000000141730A98

struct sub_000000014145BDE0_Block
{
    char unk0x00[0x0C];
    volatile long nRefs;   // +0x0C
};

struct sub_000000014145BDE0_Callable
{
    void** pVtbl;                              // +0x00
    void* pFirst;                              // +0x08
    void* pSecond;                             // +0x10
    sub_000000014145BDE0_Block* pBlock;        // +0x18
};

// 0x000000014145BDE0
sub_000000014145BDE0_Callable* sub_000000014145BDE0(const sub_000000014145BDE0_Callable* pThis, sub_000000014145BDE0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pWhere->pBlock = pThis->pBlock;
    if (pWhere->pBlock)
        _InterlockedExchangeAdd(&pWhere->pBlock->nRefs, 1);
    pWhere->pVtbl = g_0000000141730A98;
    return pWhere;
}
