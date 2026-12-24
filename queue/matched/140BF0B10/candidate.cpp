// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3B68[];   // 0x00000001416A3B68

struct Capture_140BF0B10
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140BF0B10
{
    void* pObject;                          // 0x00
    Capture_140BF0B10 tCapture;             // 0x08

    Captures_140BF0B10(const Captures_140BF0B10& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_140BF0B10
{
    void** pVtbl;                           // 0x00
    Captures_140BF0B10 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140BF0B10
Callable_140BF0B10* sub_0000000140BF0B10(const Callable_140BF0B10* pThis, Callable_140BF0B10* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BF0B10(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A3B68;
    return pWhere;
}
