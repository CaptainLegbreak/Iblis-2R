// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162E328[];   // 0x000000014162E328

struct Callable_140097340
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097340
Callable_140097340* sub_0000000140097340(const Callable_140097340* pThis, Callable_140097340* pWhere)
{
    pWhere->pVtbl = g_000000014162E328;
    return pWhere;
}
