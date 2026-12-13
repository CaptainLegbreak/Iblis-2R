// The virtual copy of a callable holding two values and a shared counted block: base vtable, members, one more reference, derived vtable.
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014181D6D8[];   // 0x000000014181D6D8

struct sub_00000001414EA410_Block
{
    char unk0x00[0x0C];
    volatile long nRefs;   // +0x0C
};

struct sub_00000001414EA410_Callable
{
    void** pVtbl;                              // +0x00
    void* pFirst;                              // +0x08
    void* pSecond;                             // +0x10
    sub_00000001414EA410_Block* pBlock;        // +0x18
};

// 0x00000001414EA410
sub_00000001414EA410_Callable* sub_00000001414EA410(const sub_00000001414EA410_Callable* pThis, sub_00000001414EA410_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pWhere->pBlock = pThis->pBlock;
    if (pWhere->pBlock)
        _InterlockedExchangeAdd(&pWhere->pBlock->nRefs, 1);
    pWhere->pVtbl = g_000000014181D6D8;
    return pWhere;
}
