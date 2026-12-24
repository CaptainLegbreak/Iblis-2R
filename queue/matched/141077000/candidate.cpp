typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0918[];   // 0x00000001416D0918

struct Owned_141077000
{
    void* p;

    Owned_141077000(Owned_141077000&& other) : p(other.p)
    {
        other.p = nullptr;
    }
};

struct Captures_141077000
{
    void* pFirst;
    Owned_141077000 tOwned;
    void* pThird;
};

struct Callable_141077000
{
    void** pVtbl;
    Captures_141077000 tCaptures;
};

// 0x0000000141077000
Callable_141077000* sub_0000000141077000(Callable_141077000* pThis, Callable_141077000* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_141077000(static_cast<Captures_141077000&&>(pThis->tCaptures));
    pWhere->pVtbl = g_00000001416D0918;
    return pWhere;
}
