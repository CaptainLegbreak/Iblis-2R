// The virtual move of a callable holding a count, a two-pointer member taken from the source, and a second count.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164E490[];   // 0x000000014164E490

struct sub_0000000140588EA0_Callable
{
    void** pVtbl;      // +0x00
    int nValue;        // +0x08
    char unk0x0C[0x04];   // +0x0C
    void* pFirst;      // +0x10
    void* pLast;       // +0x18
    int nExtra;        // +0x20
};

// 0x0000000140588EA0
sub_0000000140588EA0_Callable* sub_0000000140588EA0(sub_0000000140588EA0_Callable* pThis, sub_0000000140588EA0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nValue = pThis->nValue;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pLast = pThis->pLast;
    pThis->pFirst = nullptr;
    pThis->pLast = nullptr;
    pWhere->nExtra = pThis->nExtra;
    pWhere->pVtbl = g_000000014164E490;
    return pWhere;
}
