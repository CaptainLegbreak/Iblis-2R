typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179F9A0[];   // 0x000000014179F9A0

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct sub_0000000140D54F30_Callable
{
    void** volatile pVtbl;
    bool bFlag;                             // 0x08
    Payload_140C2D9A0 tPayload;             // 0x10
    char pad20[0x18];
    void* pValue;                           // 0x38
};

// 0x0000000140D54F30
sub_0000000140D54F30_Callable* sub_0000000140D54F30(const sub_0000000140D54F30_Callable* pThis, sub_0000000140D54F30_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    new (&pWhere->tPayload) Payload_140C2D9A0(pThis->tPayload);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_000000014179F9A0;
    return pWhere;
}
