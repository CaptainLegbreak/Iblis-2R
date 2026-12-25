// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162E1E0[];   // 0x000000014162E1E0

struct Callable_140097220
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097220
Callable_140097220* sub_0000000140097220(const Callable_140097220* pThis, Callable_140097220* pWhere)
{
    pWhere->pVtbl = g_000000014162E1E0;
    return pWhere;
}
