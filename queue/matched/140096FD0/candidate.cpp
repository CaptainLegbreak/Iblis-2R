// Copies a stateless callable: only its vtable is stored.

extern const char g_000000014162DFD0[];   // 0x000000014162DFD0

struct Callable_140096FD0
{
    const void* pVtbl;                      // 0x00
};

// 0x0000000140096FD0
Callable_140096FD0* sub_0000000140096FD0(const Callable_140096FD0* pThis, Callable_140096FD0* pWhere)
{
    pWhere->pVtbl = g_000000014162DFD0;
    return pWhere;
}
