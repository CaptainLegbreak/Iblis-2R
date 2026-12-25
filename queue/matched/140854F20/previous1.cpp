// The virtual copy of a callable: base vtable, captured state, derived vtable.
struct Block_0000000140854F20_8
{
    void* aValues[21];
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166CB00[];   // 0x000000014166CB00

struct Callable_0000000140854F20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Block_0000000140854F20_8 tBlock_8;
};

// 0x0000000140854F20
Callable_0000000140854F20* sub_0000000140854F20(const Callable_0000000140854F20* pThis, Callable_0000000140854F20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBlock_8 = pThis->tBlock_8;
    pWhere->pVtbl = g_000000014166CB00;
    return pWhere;
}
