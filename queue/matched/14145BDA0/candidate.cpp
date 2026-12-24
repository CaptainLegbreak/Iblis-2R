// The virtual move of a callable holding three pointers: base vtable, captures, the source's last capture cleared, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141730A98[];   // 0x0000000141730A98

struct MoveCallable_14145BDA0
{
    void** pVtbl;
    void* pFirst;
    void* pSecond;
    void* pOwned;
};

// 0x000000014145BDA0
MoveCallable_14145BDA0* sub_000000014145BDA0(MoveCallable_14145BDA0* pThis, MoveCallable_14145BDA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pWhere->pOwned = pThis->pOwned;
    pThis->pOwned = nullptr;
    pWhere->pVtbl = g_0000000141730A98;
    return pWhere;
}
