typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0F08[];   // 0x00000001416D0F08

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Captures_14107DE30
{
    Payload_1412F4B00 tPayload;            // 0x00
    unsigned char aUnknown10[0x38 - 0x10];
    void* pTail;                           // 0x38
    void CopyFrom(const Captures_14107DE30& tOther)
    {
        new (&tPayload) Payload_1412F4B00(tOther.tPayload);
        pTail = tOther.pTail;
    }
};

struct Callable_14107DE30
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_14107DE30 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x000000014107DE30
Callable_14107DE30* sub_000000014107DE30(const Callable_14107DE30* pThis, Callable_14107DE30* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D0F08;
    return pWhere;
}
