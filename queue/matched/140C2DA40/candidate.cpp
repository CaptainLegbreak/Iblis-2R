typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E1D0[];   // 0x000000014178E1D0

struct Payload_140C2DA40
{
    void* aData[2];

    Payload_140C2DA40(const Payload_140C2DA40& other);   // 0x000000014005D060
};

struct Captures_140C2DA40
{
    void* pValue;                   // 0x08
    Payload_140C2DA40 tPayload;            // 0x10
};

struct Callable_140C2DA40
{
    void** pVtbl;
    Captures_140C2DA40 tCaptures;
};

// 0x0000000140C2DA40
Callable_140C2DA40* sub_0000000140C2DA40(const Callable_140C2DA40* pThis, Callable_140C2DA40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C2DA40(pThis->tCaptures);
    pWhere->pVtbl = g_000000014178E1D0;
    return pWhere;
}
