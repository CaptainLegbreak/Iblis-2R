// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FFD18[];   // 0x00000001417FFD18

struct Capture_141384F70
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_141384F70
{
    Capture_141384F70 tFirst;               // 0x00
    Capture_141384F70 tSecond;              // 0x10

};

struct Callable_141384F70
{
    void** pVtbl;                           // 0x00
    Captures_141384F70 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000141384F70
Callable_141384F70* sub_0000000141384F70(const Callable_141384F70* pThis, Callable_141384F70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141384F70(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417FFD18;
    return pWhere;
}
