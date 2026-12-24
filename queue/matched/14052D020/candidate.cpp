typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// The virtual move of a callable: base vtable, captures (the owned pointer moved out), derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164C7A0[];   // 0x000000014164C7A0

struct Callable_14052D020
{
    void** pVtbl;
    void* pCapture;
    struct Owned
    {
        void* p;
        Owned(Owned&& o) : p(o.p) { o.p = nullptr; }
    } tOwned;
    int nValue;
};

// 0x000000014052D020
Callable_14052D020* sub_000000014052D020(Callable_14052D020* pThis, Callable_14052D020* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    new (&pWhere->tOwned) Callable_14052D020::Owned(static_cast<Callable_14052D020::Owned&&>(pThis->tOwned));
    pWhere->nValue = pThis->nValue;
    pWhere->pVtbl = g_000000014164C7A0;
    return pWhere;
}
