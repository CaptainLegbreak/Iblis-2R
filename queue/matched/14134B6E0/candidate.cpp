// Move-constructs the callable into dst: the base constructor sets the base vtable (0x141717548), the captures are
// moved, then the derived vtable is installed.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9F28[];   // 0x00000001417F9F28

struct Owned_14134B6E0
{
    void* pObject;

    Owned_14134B6E0& operator=(Owned_14134B6E0&& other)
    {
        pObject = other.pObject;
        other.pObject = nullptr;
        return *this;
    }
};

struct Pair_14134B6E0
{
    void* pFirst;
    void* pSecond;

    Pair_14134B6E0& operator=(const Pair_14134B6E0& other)
    {
        pFirst = other.pFirst;
        pSecond = other.pSecond;
        return *this;
    }
};

struct Callable_14134B6E0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Owned_14134B6E0 owned;                  // 0x10
    Pair_14134B6E0 pair;                    // 0x18
};

// 0x000000014134B6E0
Callable_14134B6E0* sub_000000014134B6E0(Callable_14134B6E0* pThis, Callable_14134B6E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->owned = static_cast<Owned_14134B6E0&&>(pThis->owned);
    pWhere->pair = pThis->pair;
    pWhere->pVtbl = g_00000001417F9F28;
    return pWhere;
}
