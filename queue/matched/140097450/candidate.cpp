// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DF70[];   // 0x000000014162DF70

struct Callable_140097450
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097450
Callable_140097450* sub_0000000140097450(const Callable_140097450* pThis, Callable_140097450* pWhere)
{
    pWhere->pVtbl = g_000000014162DF70;
    return pWhere;
}
