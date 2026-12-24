// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern const void* g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014162BD98[];   // 0x000000014162BD98

struct Callable_0000000140066520
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x0000000140066520
Callable_0000000140066520* sub_0000000140066520(const Callable_0000000140066520* pThis, Callable_0000000140066520* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_000000014162BD98;
    return pWhere;
}
