extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C56F8[];   // 0x00000001417C56F8

struct Inner_14113B000
{
    void* aData[12];
};

void sub_000000014113B180(Inner_14113B000* pTo, const Inner_14113B000* pFrom);   // 0x000000014113B180

struct Callable_14113B000
{
    void** pVtbl;           // 0x00
    void* pContext;         // 0x08
    short nFlags;           // 0x10
    Inner_14113B000 tInner;        // 0x18
    void* pTail;            // 0x78
};

// 0x000000014113B000
Callable_14113B000* sub_000000014113B000(const Callable_14113B000* pThis, Callable_14113B000* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->nFlags = pThis->nFlags;
    sub_000000014113B180(&pWhere->tInner, &pThis->tInner);
    pWhere->pTail = pThis->pTail;
    pWhere->pVtbl = g_00000001417C56F8;
    return pWhere;
}
