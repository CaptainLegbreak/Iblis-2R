// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DD30[];   // 0x000000014162DD30

struct Callable_140097370
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097370
Callable_140097370* sub_0000000140097370(const Callable_140097370* pThis, Callable_140097370* pWhere)
{
    pWhere->pVtbl = g_000000014162DD30;
    return pWhere;
}
