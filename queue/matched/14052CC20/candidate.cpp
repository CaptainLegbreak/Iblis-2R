// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164CB80[];   // 0x000000014164CB80

struct Capture_14052CC20
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_14052CC20
{
    Capture_14052CC20 tFirst;               // 0x00
    Capture_14052CC20 tSecond;              // 0x10

};

struct Callable_14052CC20
{
    void** pVtbl;                           // 0x00
    Captures_14052CC20 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x000000014052CC20
Callable_14052CC20* sub_000000014052CC20(const Callable_14052CC20* pThis, Callable_14052CC20* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_14052CC20(pThis->tCaptures);
    pWhere->pVtbl = g_000000014164CB80;
    return pWhere;
}
