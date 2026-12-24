extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8110[];   // 0x00000001416D8110

struct Entry_1410B6940
{
    void* aData[12];
};

Entry_1410B6940* sub_00000001410B6940(Entry_1410B6940* pTo, const Entry_1410B6940* pFrom);   // 0x00000001410B6940

struct Callable_1410B6A20
{
    void** pVtbl;           // 0x00
    void* pContext;         // 0x08
    short nFlags;           // 0x10
    Entry_1410B6940 tInner;        // 0x18
    void* pTail;            // 0x78
};

// 0x00000001410B6A20
Callable_1410B6A20* sub_00000001410B6A20(const Callable_1410B6A20* pThis, Callable_1410B6A20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->nFlags = pThis->nFlags;
    sub_00000001410B6940(&pWhere->tInner, &pThis->tInner);
    pWhere->pTail = pThis->pTail;
    pWhere->pVtbl = g_00000001416D8110;
    return pWhere;
}
