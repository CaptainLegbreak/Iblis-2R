extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8110[];   // 0x00000001416D8110

struct Inner_1410B69C0
{
    void* aData[12];
};

void Entry_1410B6B40(Inner_1410B69C0* pTo, const Inner_1410B69C0* pFrom);   // 0x00000001410B6B40

struct Callable_1410B69C0
{
    void** pVtbl;           // 0x00
    void* pContext;         // 0x08
    short nFlags;           // 0x10
    Inner_1410B69C0 tInner;        // 0x18
    void* pTail;            // 0x78
};

// 0x00000001410B69C0
Callable_1410B69C0* sub_00000001410B69C0(const Callable_1410B69C0* pThis, Callable_1410B69C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->nFlags = pThis->nFlags;
    Entry_1410B6B40(&pWhere->tInner, &pThis->tInner);
    pWhere->pTail = pThis->pTail;
    pWhere->pVtbl = g_00000001416D8110;
    return pWhere;
}
