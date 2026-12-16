// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141737CE8[];   // 0x0000000141737CE8

struct Capture_140519CE0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140519CE0
{
    Capture_140519CE0 tFirst;               // 0x00
    Capture_140519CE0 tSecond;              // 0x10

    Captures_140519CE0(const Captures_140519CE0& tOther) : tFirst(tOther.tFirst), tSecond(tOther.tSecond) {}
};

struct Callable_140519CE0
{
    void** pVtbl;                           // 0x00
    Captures_140519CE0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140519CE0
Callable_140519CE0* sub_0000000140519CE0(const Callable_140519CE0* pThis, Callable_140519CE0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140519CE0(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141737CE8;
    return pWhere;
}
