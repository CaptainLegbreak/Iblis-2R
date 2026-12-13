// 0x0000000140C21810  the virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178D498[];   // 0x000000014178D498

struct sub_0000000140C21810_Pair
{
    void* p0;
    void* p1;
};

struct sub_0000000140C21810_Rest
{
    sub_0000000140C21810_Pair tPair;
    void* pValue;
};

struct sub_0000000140C21810_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_0000000140C21810_Pair tFirst;
    sub_0000000140C21810_Rest tRest;
};

// 0x0000000140C21810
sub_0000000140C21810_Callable* sub_0000000140C21810(const sub_0000000140C21810_Callable* pThis, sub_0000000140C21810_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tFirst = pThis->tFirst;
    pWhere->tRest = pThis->tRest;
    pWhere->pVtbl = g_000000014178D498;
    return pWhere;
}
