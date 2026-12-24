// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141646658[];   // 0x0000000141646658

struct Capture_1403AD460
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1403AD460
{
    Capture_1403AD460 tFirst;               // 0x00
    Capture_1403AD460 tSecond;              // 0x10

};

struct Callable_1403AD460
{
    void** pVtbl;                           // 0x00
    Captures_1403AD460 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x00000001403AD460
Callable_1403AD460* sub_00000001403AD460(const Callable_1403AD460* pThis, Callable_1403AD460* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1403AD460(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141646658;
    return pWhere;
}
