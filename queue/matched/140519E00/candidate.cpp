// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141737D18[];   // 0x0000000141737D18

struct Capture_140519E00
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140519E00
{
    Capture_140519E00 tFirst;               // 0x00
    Capture_140519E00 tSecond;              // 0x10

    Captures_140519E00(const Captures_140519E00& tOther) : tFirst(tOther.tFirst), tSecond(tOther.tSecond) {}
};

struct Callable_140519E00
{
    void** pVtbl;                           // 0x00
    Captures_140519E00 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x0000000140519E00
Callable_140519E00* sub_0000000140519E00(const Callable_140519E00* pThis, Callable_140519E00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140519E00(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141737D18;
    return pWhere;
}
