// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DC10[];   // 0x000000014162DC10

struct Callable_1400972A0
{
    const void* pVtbl;                      // 0x00
};

// 0x00000001400972A0
Callable_1400972A0* sub_00000001400972A0(const Callable_1400972A0* pThis, Callable_1400972A0* pWhere)
{
    pWhere->pVtbl = g_000000014162DC10;
    return pWhere;
}
