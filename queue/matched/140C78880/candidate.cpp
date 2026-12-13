// The virtual copy of a callable holding a value, a shared counted block and a second value: base vtable, members, one more reference, derived vtable.
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791ED0[];   // 0x0000000141791ED0

struct sub_0000000140C78880_Block
{
    char unk0x00[0x0C];
    volatile long nRefs;   // +0x0C
};

struct sub_0000000140C78880_Callable
{
    void** pVtbl;                              // +0x00
    void* pValue;                              // +0x08
    sub_0000000140C78880_Block* pBlock;        // +0x10
    void* pExtra;                              // +0x18
};

// 0x0000000140C78880
sub_0000000140C78880_Callable* sub_0000000140C78880(const sub_0000000140C78880_Callable* pThis, sub_0000000140C78880_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    pWhere->pBlock = pThis->pBlock;
    if (pWhere->pBlock)
        _InterlockedExchangeAdd(&pWhere->pBlock->nRefs, 1);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_0000000141791ED0;
    return pWhere;
}
