// Moves this object into the storage at pWhere (a virtual relocate of a type-erased callable): the base part
// first, then the derived part, which takes ownership of the pointer at +0x10.
extern void* const g_0000000141717548[];   // 0x0000000141717548
extern void* const g_000000014178F058[];   // 0x000000014178F058

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Owned_C3BBB0
{
    void* p;

    Owned_C3BBB0(Owned_C3BBB0&& tOther)
        : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct CallableBase_C3BBB0
{
    void* const* pVtbl;
    void* p8;

    CallableBase_C3BBB0(CallableBase_C3BBB0&& tOther)
        : pVtbl(g_0000000141717548), p8(tOther.p8)
    {
    }
};

struct Callable_C3BBB0 : CallableBase_C3BBB0
{
    Owned_C3BBB0 tOwned;
    void* p18;

    Callable_C3BBB0(Callable_C3BBB0&& tOther)
        : CallableBase_C3BBB0(static_cast<CallableBase_C3BBB0&&>(tOther)), tOwned(static_cast<Owned_C3BBB0&&>(tOther.tOwned)), p18(tOther.p18)
    {
        pVtbl = g_000000014178F058;
    }
};

// 0x0000000140C3BBB0
Callable_C3BBB0* sub_0000000140C3BBB0(Callable_C3BBB0* pThis, void* pWhere)
{
    return new (pWhere) Callable_C3BBB0(static_cast<Callable_C3BBB0&&>(*pThis));
}
