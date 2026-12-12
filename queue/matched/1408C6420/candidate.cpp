// The virtual copy of a callable: base vtable, captured state, derived vtable.
struct Block_00000001408C6420_8
{
    void* aValues[21];
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759C78[];   // 0x0000000141759C78

struct Callable_00000001408C6420
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Block_00000001408C6420_8 tBlock_8;
};

// 0x00000001408C6420
Callable_00000001408C6420* sub_00000001408C6420(const Callable_00000001408C6420* pThis, Callable_00000001408C6420* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBlock_8 = pThis->tBlock_8;
    pWhere->pVtbl = g_0000000141759C78;
    return pWhere;
}
