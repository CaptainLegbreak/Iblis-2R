// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416CFE88[];   // 0x00000001416CFE88

struct Capture_141066DA0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_141066DA0
{
    void* pObject;                          // 0x00
    Capture_141066DA0 tCapture;             // 0x08

    Captures_141066DA0(const Captures_141066DA0& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_141066DA0
{
    void** pVtbl;                           // 0x00
    Captures_141066DA0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000141066DA0
Callable_141066DA0* sub_0000000141066DA0(const Callable_141066DA0* pThis, Callable_141066DA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_141066DA0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416CFE88;
    return pWhere;
}
