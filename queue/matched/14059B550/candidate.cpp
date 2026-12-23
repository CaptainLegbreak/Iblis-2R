// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141739758[];   // 0x0000000141739758

struct Capture_14059B550
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_14059B550
{
    Capture_14059B550 tFirst;               // 0x00
    Capture_14059B550 tSecond;              // 0x10

};

struct Callable_14059B550
{
    void** pVtbl;                           // 0x00
    Captures_14059B550 tCaptures;           // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// 0x000000014059B550
Callable_14059B550* sub_000000014059B550(const Callable_14059B550* pThis, Callable_14059B550* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_0000000141717B20);
    new (&pWhere->tCaptures) Captures_14059B550(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141739758;
    return pWhere;
}
