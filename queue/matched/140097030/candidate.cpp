// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162E120[];   // 0x000000014162E120

struct Callable_140097030
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140097030
Callable_140097030* sub_0000000140097030(const Callable_140097030* pThis, Callable_140097030* pWhere)
{
    pWhere->pVtbl = g_000000014162E120;
    return pWhere;
}
