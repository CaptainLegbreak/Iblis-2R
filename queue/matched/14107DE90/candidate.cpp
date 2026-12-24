// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0E78[];   // 0x00000001416D0E78

struct Capture_14107DE90
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_14107DE90
{
    void* pObject;                          // 0x00
    Capture_14107DE90 tCapture;             // 0x08

    Captures_14107DE90(const Captures_14107DE90& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_14107DE90
{
    void** pVtbl;                           // 0x00
    Captures_14107DE90 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x000000014107DE90
Callable_14107DE90* sub_000000014107DE90(const Callable_14107DE90* pThis, Callable_14107DE90* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_14107DE90(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D0E78;
    return pWhere;
}
