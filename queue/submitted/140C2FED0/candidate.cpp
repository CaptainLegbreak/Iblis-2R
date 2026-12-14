// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E370[];   // 0x000000014178E370

struct Capture_140C2FED0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140C2FED0
{
    void* pObject;                          // 0x00
    Capture_140C2FED0 tCapture;             // 0x08

    Captures_140C2FED0(const Captures_140C2FED0& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_140C2FED0
{
    void** pVtbl;                           // 0x00
    Captures_140C2FED0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140C2FED0
Callable_140C2FED0* sub_0000000140C2FED0(const Callable_140C2FED0* pThis, Callable_140C2FED0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C2FED0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014178E370;
    return pWhere;
}
