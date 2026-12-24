typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4410[];   // 0x00000001416A4410

struct Shared_140BFA540
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140BFA540
{
    Shared_140BFA540* p;

    Ref_140BFA540(const Ref_140BFA540& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140BFA540
{
    void* pFirst;                   // 0x08
    Ref_140BFA540 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140BFA540
{
    void** pVtbl;
    Captures_140BFA540 tCaptures;
};

// 0x0000000140BFA540
Callable_140BFA540* sub_0000000140BFA540(const Callable_140BFA540* pThis, Callable_140BFA540* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BFA540(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4410;
    return pWhere;
}
