typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9D88[];   // 0x00000001417F9D88

struct Owned_14134B450
{
    void* p;

    Owned_14134B450(Owned_14134B450&& other) : p(other.p)
    {
        other.p = nullptr;
    }
};

struct Captures_14134B450
{
    void* pFirst;                   // 0x08
    void* pSecond;                  // 0x10
    void* pThird;                   // 0x18
    void* pFourth;                  // 0x20
    Owned_14134B450 tOwned;         // 0x28
};

struct Callable_14134B450
{
    void** pVtbl;
    Captures_14134B450 tCaptures;
};

// Moves the callable into the given storage.
// 0x000000014134B450
Callable_14134B450* sub_000000014134B450(Callable_14134B450* pThis, Callable_14134B450* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14134B450(static_cast<Captures_14134B450&&>(pThis->tCaptures));
    pWhere->pVtbl = g_00000001417F9D88;
    return pWhere;
}
