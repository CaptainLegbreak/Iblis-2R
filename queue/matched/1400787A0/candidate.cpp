// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern void* g_000000014162BF50[];   // 0x000000014162BF50

struct Callable_00000001400787A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x00000001400787A0
Callable_00000001400787A0* sub_00000001400787A0(const Callable_00000001400787A0* pThis, Callable_00000001400787A0* pWhere)
{
    pWhere->pVtbl = g_000000014162BBF0;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014162BF50;
    return pWhere;
}
