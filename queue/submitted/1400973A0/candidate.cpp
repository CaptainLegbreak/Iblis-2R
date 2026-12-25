// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DE20[];   // 0x000000014162DE20

struct Callable_1400973A0
{
    const void* pVtbl;                      // 0x00
};

// 0x00000001400973A0
Callable_1400973A0* sub_00000001400973A0(const Callable_1400973A0* pThis, Callable_1400973A0* pWhere)
{
    pWhere->pVtbl = g_000000014162DE20;
    return pWhere;
}
