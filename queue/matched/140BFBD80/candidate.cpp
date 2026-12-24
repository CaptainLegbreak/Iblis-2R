typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4720[];   // 0x00000001416A4720

struct Shared_140BFBD80
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140BFBD80
{
    Shared_140BFBD80* p;

    Ref_140BFBD80(const Ref_140BFBD80& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140BFBD80
{
    void* pFirst;                   // 0x08
    Ref_140BFBD80 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140BFBD80
{
    void** pVtbl;
    Captures_140BFBD80 tCaptures;
};

// 0x0000000140BFBD80
Callable_140BFBD80* sub_0000000140BFBD80(const Callable_140BFBD80* pThis, Callable_140BFBD80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BFBD80(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4720;
    return pWhere;
}
