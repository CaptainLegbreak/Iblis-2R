// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162E1B0[];   // 0x000000014162E1B0

struct Callable_140097000
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097000
Callable_140097000* sub_0000000140097000(const Callable_140097000* pThis, Callable_140097000* pWhere)
{
    pWhere->pVtbl = g_000000014162E1B0;
    return pWhere;
}
