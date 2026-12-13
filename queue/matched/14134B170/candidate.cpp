// Move-constructs the callable into dst: the base constructor sets the base vtable (0x141717548), the captures are
// copied and the owned pointer taken from src, then the derived vtable is installed.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9E60[];   // 0x00000001417F9E60

struct Callable_14134B170
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    void* pFourth;                          // 0x20
};

// 0x000000014134B170
Callable_14134B170* sub_000000014134B170(Callable_14134B170* pThis, Callable_14134B170* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pWhere->pThird = pThis->pThird;
    pWhere->pFourth = pThis->pFourth;
    pThis->pFourth = nullptr;
    pWhere->pVtbl = g_00000001417F9E60;
    return pWhere;
}
