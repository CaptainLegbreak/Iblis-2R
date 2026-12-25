// 0x0000000140BA6B40  the virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169FFF8[];   // 0x000000014169FFF8

struct sub_0000000140BA6B40_Pair
{
    void* p0;
    void* p1;
};

struct sub_0000000140BA6B40_Rest
{
    sub_0000000140BA6B40_Pair tPair;
    void* pValue;
};

struct sub_0000000140BA6B40_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_0000000140BA6B40_Pair tFirst;
    sub_0000000140BA6B40_Rest tRest;
};

// 0x0000000140BA6B40
sub_0000000140BA6B40_Callable* sub_0000000140BA6B40(const sub_0000000140BA6B40_Callable* pThis, sub_0000000140BA6B40_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tFirst = pThis->tFirst;
    pWhere->tRest = pThis->tRest;
    pWhere->pVtbl = g_000000014169FFF8;
    return pWhere;
}
