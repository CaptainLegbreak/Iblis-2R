// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417132B0[];   // 0x00000001417132B0

struct Capture_1412F67A0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1412F67A0
{
    Capture_1412F67A0 tFirst;               // 0x00
    Capture_1412F67A0 tSecond;              // 0x10

};

struct Callable_1412F67A0
{
    void** pVtbl;                           // 0x00
    Captures_1412F67A0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001412F67A0
Callable_1412F67A0* sub_00000001412F67A0(const Callable_1412F67A0* pThis, Callable_1412F67A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1412F67A0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417132B0;
    return pWhere;
}
