// The virtual copy of a callable capturing a flag, a payload and a pointer: base vtable, flag, the payload through
// its copy constructor, the pointer, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164B010[];   // 0x000000014164B010

struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};

struct Callable_00000001404A1130
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    Payload_140BB2AB0 tPayload;   // 0x10
    unsigned char pad20[0x18];    // 0x20
    void* pContext;          // 0x38
};

// 0x00000001404A1130
Callable_00000001404A1130* sub_00000001404A1130(const Callable_00000001404A1130* pThis, Callable_00000001404A1130* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    new (&pWhere->tPayload) Payload_140BB2AB0(pThis->tPayload);
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_000000014164B010;
    return pWhere;
}
