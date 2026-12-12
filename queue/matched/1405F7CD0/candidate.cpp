// The virtual move of a callable holding a count, a two-pointer member taken from the source, and a second count.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014173B0D0[];   // 0x000000014173B0D0

struct sub_00000001405F7CD0_Callable
{
    void** pVtbl;      // +0x00
    int nValue;        // +0x08
    char unk0x0C[0x04];   // +0x0C
    void* pFirst;      // +0x10
    void* pLast;       // +0x18
    int nExtra;        // +0x20
};

// 0x00000001405F7CD0
sub_00000001405F7CD0_Callable* sub_00000001405F7CD0(sub_00000001405F7CD0_Callable* pThis, sub_00000001405F7CD0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nValue = pThis->nValue;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pLast = pThis->pLast;
    pThis->pFirst = nullptr;
    pThis->pLast = nullptr;
    pWhere->nExtra = pThis->nExtra;
    pWhere->pVtbl = g_000000014173B0D0;
    return pWhere;
}
