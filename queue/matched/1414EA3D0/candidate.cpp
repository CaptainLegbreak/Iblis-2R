// The virtual move of a callable holding three pointers: base vtable, captures, the source's last capture cleared, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014181D6D8[];   // 0x000000014181D6D8

struct MoveCallable_1414EA3D0
{
    void** pVtbl;
    void* pFirst;
    void* pSecond;
    void* pOwned;
};

// 0x00000001414EA3D0
MoveCallable_1414EA3D0* sub_00000001414EA3D0(MoveCallable_1414EA3D0* pThis, MoveCallable_1414EA3D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pWhere->pOwned = pThis->pOwned;
    pThis->pOwned = nullptr;
    pWhere->pVtbl = g_000000014181D6D8;
    return pWhere;
}
