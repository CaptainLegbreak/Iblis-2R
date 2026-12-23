typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// The virtual move of a callable: base vtable, captures (the owned pointer moved out), derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141739398[];   // 0x0000000141739398

struct Callable_14059B950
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

// 0x000000014059B950
Callable_14059B950* sub_000000014059B950(Callable_14059B950* pThis, Callable_14059B950* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    new (&pWhere->tOwned) Callable_14059B950::Owned(static_cast<Callable_14059B950::Owned&&>(pThis->tOwned));
    pWhere->nValue = pThis->nValue;
    pWhere->pVtbl = g_0000000141739398;
    return pWhere;
}
