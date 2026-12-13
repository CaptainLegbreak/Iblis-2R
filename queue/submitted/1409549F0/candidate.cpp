extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E340[];   // 0x000000014175E340

struct Shared_1409549F0
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
};
struct Bound_1409549F0
{
    Payload_1402A5F60 tPayload;             // 0x00
    Shared_1409549F0* pShared;              // 0xB8
};
struct Callable_1409549F0
{
    void** pVtbl;                           // 0x00
    Bound_1409549F0 tBound;                 // 0x08
};

__forceinline void CopyBound_1409549F0(Bound_1409549F0* pTo, const Bound_1409549F0* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    Shared_1409549F0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefCount, 1);
}

// Copies the callable into pWhere: the bound payload, then the shared pointer with one more reference.
// 0x00000001409549F0
Callable_1409549F0* sub_00000001409549F0(const Callable_1409549F0* pThis, Callable_1409549F0* pWhere)
{
    const Bound_1409549F0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_1409549F0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_000000014175E340;
    return pWhere;
}
