// 0x00000001403594B0  the virtual copy of a callable with a 0x518-byte capture block: base vtable, captures copied, derived vtable

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417324F8[];   // 0x00000001417324F8

struct sub_00000001403594B0_Captures
{
    char data[0x518];
};

struct sub_00000001403594B0_Callable
{
    void** pVtbl;
    sub_00000001403594B0_Captures tCaptures;
};

// 0x00000001403594B0
sub_00000001403594B0_Callable* sub_00000001403594B0(sub_00000001403594B0_Callable* pThis, sub_00000001403594B0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCaptures = pThis->tCaptures;
    pWhere->pVtbl = g_00000001417324F8;
    return pWhere;
}
