// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DBE0[];   // 0x000000014162DBE0

struct Callable_1400971A0
{
    const void* pVtbl;                      // 0x00
};

// 0x00000001400971A0
Callable_1400971A0* sub_00000001400971A0(const Callable_1400971A0* pThis, Callable_1400971A0* pWhere)
{
    pWhere->pVtbl = g_000000014162DBE0;
    return pWhere;
}
