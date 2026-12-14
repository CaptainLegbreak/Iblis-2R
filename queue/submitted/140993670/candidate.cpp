// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175FB58[];   // 0x000000014175FB58

struct Capture_140993670
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140993670
{
    Capture_140993670 tFirst;               // 0x00
    Capture_140993670 tSecond;              // 0x10

};

struct Callable_140993670
{
    void** pVtbl;                           // 0x00
    Captures_140993670 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140993670
Callable_140993670* sub_0000000140993670(const Callable_140993670* pThis, Callable_140993670* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140993670(pThis->tCaptures);
    pWhere->pVtbl = g_000000014175FB58;
    return pWhere;
}
