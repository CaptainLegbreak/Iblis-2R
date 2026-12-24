extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141671158[];   // 0x0000000141671158

struct Shared_1408E1CE0
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
};
struct Bound_1408E1CE0
{
    Payload_14025E210 tPayload;             // 0x00
    Shared_1408E1CE0* pShared;              // 0xB8
};
struct Callable_1408E1CE0
{
    void** pVtbl;                           // 0x00
    Bound_1408E1CE0 tBound;                 // 0x08
};

__forceinline void CopyBound_1408E1CE0(Bound_1408E1CE0* pTo, const Bound_1408E1CE0* pFrom)
{
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    Shared_1408E1CE0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefCount, 1);
}

// Copies the callable into pWhere: the bound payload, then the shared pointer with one more reference.
// 0x00000001408E1CE0
Callable_1408E1CE0* sub_00000001408E1CE0(const Callable_1408E1CE0* pThis, Callable_1408E1CE0* pWhere)
{
    const Bound_1408E1CE0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1408E1CE0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_0000000141671158;
    return pWhere;
}
