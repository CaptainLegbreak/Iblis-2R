typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E190[];   // 0x000000014178E190

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Captures_140C2D9A0
{
    void* pValue;                   // 0x08
    Payload_140C2D9A0 tPayload;            // 0x10
};

struct Callable_140C2D9A0
{
    void** pVtbl;
    Captures_140C2D9A0 tCaptures;
};

// 0x0000000140C2D9A0
Callable_140C2D9A0* sub_0000000140C2D9A0(const Callable_140C2D9A0* pThis, Callable_140C2D9A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C2D9A0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014178E190;
    return pWhere;
}
