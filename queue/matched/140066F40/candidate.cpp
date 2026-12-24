// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern void* g_000000014162BDB0[];   // 0x000000014162BDB0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140066F40
Callable* sub_0000000140066F40(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162BBF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014162BDB0;
    return pWhere;
}
