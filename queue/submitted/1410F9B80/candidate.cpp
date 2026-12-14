// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDD08[];   // 0x00000001417BDD08

struct Capture_1410F9B80
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1410F9B80
{
    void* pObject;                          // 0x00
    Capture_1410F9B80 tCapture;             // 0x08

    Captures_1410F9B80(const Captures_1410F9B80& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_1410F9B80
{
    void** pVtbl;                           // 0x00
    Captures_1410F9B80 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001410F9B80
Callable_1410F9B80* sub_00000001410F9B80(const Callable_1410F9B80* pThis, Callable_1410F9B80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_1410F9B80(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BDD08;
    return pWhere;
}
