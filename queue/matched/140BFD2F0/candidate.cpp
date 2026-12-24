// The virtual copy of a callable holding a value, a shared counted block and a second value: base vtable, members, one more reference, derived vtable.
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4908[];   // 0x00000001416A4908

struct sub_0000000140BFD2F0_Block
{
    char unk0x00[0x0C];
    volatile long nRefs;   // +0x0C
};

struct sub_0000000140BFD2F0_Callable
{
    void** pVtbl;                              // +0x00
    void* pValue;                              // +0x08
    sub_0000000140BFD2F0_Block* pBlock;        // +0x10
    void* pExtra;                              // +0x18
};

// 0x0000000140BFD2F0
sub_0000000140BFD2F0_Callable* sub_0000000140BFD2F0(const sub_0000000140BFD2F0_Callable* pThis, sub_0000000140BFD2F0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    pWhere->pBlock = pThis->pBlock;
    if (pWhere->pBlock)
        _InterlockedExchangeAdd(&pWhere->pBlock->nRefs, 1);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001416A4908;
    return pWhere;
}
