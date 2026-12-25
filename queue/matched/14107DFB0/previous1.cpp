typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0EA8[];   // 0x00000001416D0EA8

struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};

struct Captures_14107DFB0
{
    Payload_140BB2AB0 tPayload;            // 0x00
    unsigned char aUnknown10[0x30 - 0x10];
    void* pTail;                           // 0x30
    void CopyFrom(const Captures_14107DFB0& tOther)
    {
        new (&tPayload) Payload_140BB2AB0(tOther.tPayload);
        pTail = tOther.pTail;
    }
};

struct Callable_14107DFB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_14107DFB0 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x000000014107DFB0
Callable_14107DFB0* sub_000000014107DFB0(const Callable_14107DFB0* pThis, Callable_14107DFB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D0EA8;
    return pWhere;
}
