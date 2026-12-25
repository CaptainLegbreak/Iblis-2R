// Copies a stateless callable: only its vtable is stored.

extern void* g_000000014162DC40[];   // 0x000000014162DC40

struct Callable_140097990
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097990
Callable_140097990* sub_0000000140097990(const Callable_140097990* pThis, Callable_140097990* pWhere)
{
    pWhere->pVtbl = g_000000014162DC40;
    return pWhere;
}
