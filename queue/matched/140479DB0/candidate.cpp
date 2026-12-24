// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern void* g_0000000141648170[];   // 0x0000000141648170

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140479DB0
Callable* sub_0000000140479DB0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162BBF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141648170;
    return pWhere;
}
