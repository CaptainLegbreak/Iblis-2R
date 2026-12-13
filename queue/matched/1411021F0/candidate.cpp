typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE578[];   // 0x00000001417BE578

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Captures_1411021F0
{
    Payload_1413832F0 tPayload;            // 0x00
    unsigned char aUnknown10[0x38 - 0x10];
    void* pTail;                           // 0x38
    void CopyFrom(const Captures_1411021F0& tOther)
    {
        new (&tPayload) Payload_1413832F0(tOther.tPayload);
        pTail = tOther.pTail;
    }
};

struct Callable_1411021F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_1411021F0 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x00000001411021F0
Callable_1411021F0* sub_00000001411021F0(const Callable_1411021F0* pThis, Callable_1411021F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BE578;
    return pWhere;
}
