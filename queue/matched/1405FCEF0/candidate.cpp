// Ported by tools/clone_port.py from the verified 0x0000000140405E50 (sub_0000000140405E50): the same code once relocations are masked.
// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_000000014173B338[];   // 0x000000014173B338

struct Capture_140405E50
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140405E50
{
    Capture_140405E50 tFirst;               // 0x00
    Capture_140405E50 tSecond;              // 0x10

};

struct Callable_140405E50
{
    void** pVtbl;                           // 0x00
    Captures_140405E50 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001405FCEF0
Callable_140405E50* sub_00000001405FCEF0(const Callable_140405E50* pThis, Callable_140405E50* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_140405E50(pThis->tCaptures);
    pWhere->pVtbl = g_000000014173B338;
    return pWhere;
}
