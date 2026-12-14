// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141758EE8[];   // 0x0000000141758EE8

struct Captures_140847EC0
{
    void* pObject;                          // 0x00

    Captures_140847EC0(Captures_140847EC0&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_140847EC0
{
    void** pVtbl;                           // 0x00
    Captures_140847EC0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140847EC0
Callable_140847EC0* sub_0000000140847EC0(Callable_140847EC0* pThis, Callable_140847EC0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_140847EC0(static_cast<Captures_140847EC0&&>(pThis->tCaptures));
    pWhere->pVtbl = g_0000000141758EE8;
    return pWhere;
}
