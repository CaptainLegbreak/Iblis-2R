typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4658[];   // 0x00000001416A4658

struct Shared_140BFB410
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140BFB410
{
    Shared_140BFB410* p;

    Ref_140BFB410(const Ref_140BFB410& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140BFB410
{
    void* pFirst;                   // 0x08
    Ref_140BFB410 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140BFB410
{
    void** pVtbl;
    Captures_140BFB410 tCaptures;
};

// 0x0000000140BFB410
Callable_140BFB410* sub_0000000140BFB410(const Callable_140BFB410* pThis, Callable_140BFB410* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BFB410(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4658;
    return pWhere;
}
