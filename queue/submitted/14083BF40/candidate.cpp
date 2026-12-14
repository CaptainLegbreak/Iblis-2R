// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417589B8[];   // 0x00000001417589B8

struct Captures_14083BF40
{
    void* pObject;                          // 0x00

    Captures_14083BF40(Captures_14083BF40&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_14083BF40
{
    void** pVtbl;                           // 0x00
    Captures_14083BF40 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x000000014083BF40
Callable_14083BF40* sub_000000014083BF40(Callable_14083BF40* pThis, Callable_14083BF40* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_14083BF40(static_cast<Captures_14083BF40&&>(pThis->tCaptures));
    pWhere->pVtbl = g_00000001417589B8;
    return pWhere;
}
