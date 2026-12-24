// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164B3A8[];   // 0x000000014164B3A8

struct Capture_1404ABA10
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1404ABA10
{
    Capture_1404ABA10 tFirst;               // 0x00
    Capture_1404ABA10 tSecond;              // 0x10

    Captures_1404ABA10(const Captures_1404ABA10& tOther) : tFirst(tOther.tFirst), tSecond(tOther.tSecond) {}
};

struct Callable_1404ABA10
{
    void** pVtbl;                           // 0x00
    Captures_1404ABA10 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001404ABA10
Callable_1404ABA10* sub_00000001404ABA10(const Callable_1404ABA10* pThis, Callable_1404ABA10* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1404ABA10(pThis->tCaptures);
    pWhere->pVtbl = g_000000014164B3A8;
    return pWhere;
}
