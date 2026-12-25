// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DD60[];   // 0x000000014162DD60

struct Callable_140097180
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097180
Callable_140097180* sub_0000000140097180(const Callable_140097180* pThis, Callable_140097180* pWhere)
{
    pWhere->pVtbl = g_000000014162DD60;
    return pWhere;
}
