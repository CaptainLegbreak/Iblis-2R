// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE328[];   // 0x00000001417BE328

struct Capture_141102430
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_141102430
{
    void* pObject;                          // 0x00
    Capture_141102430 tCapture;             // 0x08

    Captures_141102430(const Captures_141102430& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_141102430
{
    void** pVtbl;                           // 0x00
    Captures_141102430 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000141102430
Callable_141102430* sub_0000000141102430(const Callable_141102430* pThis, Callable_141102430* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141102430(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BE328;
    return pWhere;
}
