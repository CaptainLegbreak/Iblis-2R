typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4810[];   // 0x00000001416A4810

struct Shared_140BFC9D0
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140BFC9D0
{
    Shared_140BFC9D0* p;

    Ref_140BFC9D0(const Ref_140BFC9D0& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140BFC9D0
{
    void* pFirst;                   // 0x08
    Ref_140BFC9D0 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140BFC9D0
{
    void** pVtbl;
    Captures_140BFC9D0 tCaptures;
};

// 0x0000000140BFC9D0
Callable_140BFC9D0* sub_0000000140BFC9D0(const Callable_140BFC9D0* pThis, Callable_140BFC9D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BFC9D0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4810;
    return pWhere;
}
