extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C56F8[];   // 0x00000001417C56F8

struct Entry_14113AF80
{
    void* aData[12];
};

Entry_14113AF80* sub_000000014113AF80(Entry_14113AF80* pTo, const Entry_14113AF80* pFrom);   // 0x000000014113AF80

struct Callable_14113B060
{
    void** pVtbl;           // 0x00
    void* pContext;         // 0x08
    short nFlags;           // 0x10
    Entry_14113AF80 tInner;        // 0x18
    void* pTail;            // 0x78
};

// 0x000000014113B060
Callable_14113B060* sub_000000014113B060(const Callable_14113B060* pThis, Callable_14113B060* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->nFlags = pThis->nFlags;
    sub_000000014113AF80(&pWhere->tInner, &pThis->tInner);
    pWhere->pTail = pThis->pTail;
    pWhere->pVtbl = g_00000001417C56F8;
    return pWhere;
}
