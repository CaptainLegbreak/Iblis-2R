// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175BE58[];   // 0x000000014175BE58

struct Captures_1408F69C0
{
    void* pObject;                          // 0x00

    Captures_1408F69C0(Captures_1408F69C0&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_1408F69C0
{
    void** pVtbl;                           // 0x00
    Captures_1408F69C0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001408F69C0
Callable_1408F69C0* sub_00000001408F69C0(Callable_1408F69C0* pThis, Callable_1408F69C0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_1408F69C0(static_cast<Captures_1408F69C0&&>(pThis->tCaptures));
    pWhere->pVtbl = g_000000014175BE58;
    return pWhere;
}
