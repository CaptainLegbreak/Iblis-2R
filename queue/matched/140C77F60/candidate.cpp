typedef unsigned long long size_t;

extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791DD0[];   // 0x0000000141791DD0

struct Shared_140C77F60
{
    char _pad00[0x0C];
    long nRefCount;                 // 0x0C
};

struct Ref_140C77F60
{
    Shared_140C77F60* p;

    Ref_140C77F60(const Ref_140C77F60& other) : p(other.p)
    {
        if (p)
        {
            _InterlockedExchangeAdd(&p->nRefCount, 1);
        }
    }
};

struct Captures_140C77F60
{
    void* pFirst;                   // 0x08
    Ref_140C77F60 tShared;                 // 0x10
    void* pThird;                   // 0x18
};

struct Callable_140C77F60
{
    void** pVtbl;
    Captures_140C77F60 tCaptures;
};

// 0x0000000140C77F60
Callable_140C77F60* sub_0000000140C77F60(const Callable_140C77F60* pThis, Callable_140C77F60* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C77F60(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141791DD0;
    return pWhere;
}
