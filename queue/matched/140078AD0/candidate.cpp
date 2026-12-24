// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern void* g_000000014162BFB0[];   // 0x000000014162BFB0

struct Callable_0000000140078AD0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x0000000140078AD0
Callable_0000000140078AD0* sub_0000000140078AD0(const Callable_0000000140078AD0* pThis, Callable_0000000140078AD0* pWhere)
{
    pWhere->pVtbl = g_000000014162BBF0;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014162BFB0;
    return pWhere;
}
