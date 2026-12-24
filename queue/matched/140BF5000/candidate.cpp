typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4048[];   // 0x00000001416A4048

struct Shared_140BF5000
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140BF5000
{
    Shared_140BF5000* p;

    Ref_140BF5000(const Ref_140BF5000& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140BF5000
{
    void* pFirst;                   // 0x08
    Ref_140BF5000 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140BF5000
{
    void** pVtbl;
    Captures_140BF5000 tCaptures;
};

// 0x0000000140BF5000
Callable_140BF5000* sub_0000000140BF5000(const Callable_140BF5000* pThis, Callable_140BF5000* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BF5000(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4048;
    return pWhere;
}
