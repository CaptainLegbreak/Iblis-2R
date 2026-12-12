// The virtual copy of a callable holding 64 bytes of captures: base vtable, captures copied in place, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E6D8[];   // 0x000000014175E6D8

struct Captures_14097C0E0
{
    unsigned long long a[8];
};

struct Callable_14097C0E0
{
    void** pVtbl;
    Captures_14097C0E0 tCaptures;
};

// 0x000000014097C0E0
Callable_14097C0E0* sub_000000014097C0E0(const Callable_14097C0E0* pThis, Callable_14097C0E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14097C0E0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014175E6D8;
    return pWhere;
}
