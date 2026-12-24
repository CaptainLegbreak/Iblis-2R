// The virtual move of a two-member callable: base vtable, moved captures (source emptied), derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9FA8[];   // 0x00000001417F9FA8

struct Callable
{
    void** pVtbl;
    void* pCapture;
    void* pSecond;
};

// 0x000000014134B500
Callable* sub_000000014134B500(Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pSecond = pThis->pSecond;
    pThis->pCapture = nullptr;
    pThis->pSecond = nullptr;
    pWhere->pVtbl = g_00000001417F9FA8;
    return pWhere;
}
