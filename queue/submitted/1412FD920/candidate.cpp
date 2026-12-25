// Copies a stateless callable: only its vtable is stored.

extern const char g_00000001417150C0[];   // 0x00000001417150C0

struct Callable_1412FD920
{
    const void* pVtbl;                      // 0x00
};

// 0x00000001412FD920
Callable_1412FD920* sub_00000001412FD920(const Callable_1412FD920* pThis, Callable_1412FD920* pWhere)
{
    pWhere->pVtbl = g_00000001417150C0;
    return pWhere;
}
