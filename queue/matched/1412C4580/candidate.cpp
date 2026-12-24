// Move-constructs the callable into dst: the base constructor sets the base vtable (0x14162B7F8), the captures are
// moved, then the derived vtable is installed.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C8A8[];   // 0x000000014170C8A8

struct Owned_1412C4580
{
    void* pObject;

    Owned_1412C4580& operator=(Owned_1412C4580&& other)
    {
        pObject = other.pObject;
        other.pObject = nullptr;
        return *this;
    }
};

struct Pair_1412C4580
{
    void* pFirst;
    void* pSecond;

    Pair_1412C4580& operator=(const Pair_1412C4580& other)
    {
        pFirst = other.pFirst;
        pSecond = other.pSecond;
        return *this;
    }
};

struct Callable_1412C4580
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Owned_1412C4580 owned;                  // 0x10
    Pair_1412C4580 pair;                    // 0x18
};

// 0x00000001412C4580
Callable_1412C4580* sub_00000001412C4580(Callable_1412C4580* pThis, Callable_1412C4580* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->owned = static_cast<Owned_1412C4580&&>(pThis->owned);
    pWhere->pair = pThis->pair;
    pWhere->pVtbl = g_000000014170C8A8;
    return pWhere;
}
