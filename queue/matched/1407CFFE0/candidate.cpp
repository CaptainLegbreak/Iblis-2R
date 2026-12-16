// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a 12-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417553B8[];   // 0x00000001417553B8

struct Capture_1407CFFE0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Captures_1407CFFE0
{
    Capture_1407CFFE0 tValue;               // 0x00
};

struct Callable_1407CFFE0
{
    void** pVtbl;                           // 0x00
    Captures_1407CFFE0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001407CFFE0
Callable_1407CFFE0* sub_00000001407CFFE0(const Callable_1407CFFE0* pThis, Callable_1407CFFE0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_1407CFFE0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417553B8;
    return pWhere;
}
