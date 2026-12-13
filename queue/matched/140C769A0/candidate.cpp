typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791C18[];   // 0x0000000141791C18

struct Shared_140C769A0
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140C769A0
{
    Shared_140C769A0* p;

    Ref_140C769A0(const Ref_140C769A0& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140C769A0
{
    void* pFirst;                   // 0x08
    Ref_140C769A0 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140C769A0
{
    void** pVtbl;
    Captures_140C769A0 tCaptures;
};

// 0x0000000140C769A0
Callable_140C769A0* sub_0000000140C769A0(const Callable_140C769A0* pThis, Callable_140C769A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C769A0(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141791C18;
    return pWhere;
}
