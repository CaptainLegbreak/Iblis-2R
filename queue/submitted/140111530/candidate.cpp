// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141630518[];   // 0x0000000141630518

struct Callable_0000000140111530
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nField_8;
};

// 0x0000000140111530
Callable_0000000140111530* sub_0000000140111530(const Callable_0000000140111530* pThis, Callable_0000000140111530* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_0000000141630518;
    return pWhere;
}
