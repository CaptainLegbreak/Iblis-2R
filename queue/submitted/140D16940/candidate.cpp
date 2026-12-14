// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014179CB58[];   // 0x000000014179CB58

struct Capture_140D16940
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140D16940
{
    Capture_140D16940 tFirst;               // 0x00
    Capture_140D16940 tSecond;              // 0x10

};

struct Callable_140D16940
{
    void** pVtbl;                           // 0x00
    Captures_140D16940 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140D16940
Callable_140D16940* sub_0000000140D16940(const Callable_140D16940* pThis, Callable_140D16940* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_140D16940(pThis->tCaptures);
    pWhere->pVtbl = g_000000014179CB58;
    return pWhere;
}
