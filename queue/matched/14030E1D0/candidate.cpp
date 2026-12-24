// 0x000000014030E1D0  the virtual copy of a callable with a 0x518-byte capture block: base vtable, captures copied, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645DC8[];   // 0x0000000141645DC8

struct sub_000000014030E1D0_Captures
{
    char data[0x518];
};

struct sub_000000014030E1D0_Callable
{
    void** pVtbl;
    sub_000000014030E1D0_Captures tCaptures;
};

// 0x000000014030E1D0
sub_000000014030E1D0_Callable* sub_000000014030E1D0(sub_000000014030E1D0_Callable* pThis, sub_000000014030E1D0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCaptures = pThis->tCaptures;
    pWhere->pVtbl = g_0000000141645DC8;
    return pWhere;
}
