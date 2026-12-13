// The virtual copy of a callable capturing a flag, a payload and a pointer: base vtable, flag, the payload through
// its copy constructor, the pointer, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736DA0[];   // 0x0000000141736DA0

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Callable_00000001404DFC20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    Payload_140C2D9A0 tPayload;   // 0x10
    unsigned char pad20[0x18];    // 0x20
    void* pContext;          // 0x38
};

// 0x00000001404DFC20
Callable_00000001404DFC20* sub_00000001404DFC20(const Callable_00000001404DFC20* pThis, Callable_00000001404DFC20* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    new (&pWhere->tPayload) Payload_140C2D9A0(pThis->tPayload);
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_0000000141736DA0;
    return pWhere;
}
