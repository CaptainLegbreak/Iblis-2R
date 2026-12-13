extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178C768[];   // 0x000000014178C768
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Bound_140C104D0
{
    Payload_1413832F0 tPayload;     // 0x00
    char pad10[0x18];
    int nValue;                     // 0x28
    void* pContext;                 // 0x30

    void CopyFrom(const Bound_140C104D0& other)
    {
        new (&tPayload) Payload_1413832F0(other.tPayload);
        nValue = other.nValue;
        pContext = other.pContext;
    }
};

struct Callable_140C104D0
{
    void** pVtbl;                   // 0x00
    Bound_140C104D0 tBound;          // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140C104D0
Callable_140C104D0* sub_0000000140C104D0(const Callable_140C104D0* pThis, Callable_140C104D0* pWhere)
{
    const Bound_140C104D0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014178C768;
    return pWhere;
}
