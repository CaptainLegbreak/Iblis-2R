typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE548[];   // 0x00000001417BE548

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Captures_141102370
{
    Payload_140C2D9A0 tPayload;            // 0x00
    unsigned char aUnknown10[0x30 - 0x10];
    void* pTail;                           // 0x30
    void CopyFrom(const Captures_141102370& tOther)
    {
        new (&tPayload) Payload_140C2D9A0(tOther.tPayload);
        pTail = tOther.pTail;
    }
};

struct Callable_141102370
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_141102370 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x0000000141102370
Callable_141102370* sub_0000000141102370(const Callable_141102370* pThis, Callable_141102370* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BE548;
    return pWhere;
}
