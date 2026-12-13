typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDF28[];   // 0x00000001417BDF28

struct Owned_1410FB4A0
{
    void* p;

    Owned_1410FB4A0(Owned_1410FB4A0&& other) : p(other.p)
    {
        other.p = nullptr;
    }
};

struct Captures_1410FB4A0
{
    void* pFirst;
    Owned_1410FB4A0 tOwned;
    void* pThird;
};

struct Callable_1410FB4A0
{
    void** pVtbl;
    Captures_1410FB4A0 tCaptures;
};

// 0x00000001410FB4A0
Callable_1410FB4A0* sub_00000001410FB4A0(Callable_1410FB4A0* pThis, Callable_1410FB4A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_1410FB4A0(static_cast<Captures_1410FB4A0&&>(pThis->tCaptures));
    pWhere->pVtbl = g_00000001417BDF28;
    return pWhere;
}
