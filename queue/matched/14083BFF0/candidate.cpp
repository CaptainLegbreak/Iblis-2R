// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417589D0[];   // 0x00000001417589D0

struct Captures_14083BFF0
{
    void* pObject;                          // 0x00

    Captures_14083BFF0(Captures_14083BFF0&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_14083BFF0
{
    void** pVtbl;                           // 0x00
    Captures_14083BFF0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x000000014083BFF0
Callable_14083BFF0* sub_000000014083BFF0(Callable_14083BFF0* pThis, Callable_14083BFF0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_14083BFF0(static_cast<Captures_14083BFF0&&>(pThis->tCaptures));
    pWhere->pVtbl = g_00000001417589D0;
    return pWhere;
}
