// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DC70[];   // 0x000000014162DC70

struct Callable_1400973F0
{
    const void* pVtbl;                      // 0x00
};

// 0x00000001400973F0
Callable_1400973F0* sub_00000001400973F0(const Callable_1400973F0* pThis, Callable_1400973F0* pWhere)
{
    pWhere->pVtbl = g_000000014162DC70;
    return pWhere;
}
