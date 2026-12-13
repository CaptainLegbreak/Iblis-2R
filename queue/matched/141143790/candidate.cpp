// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C5B40[];   // 0x00000001417C5B40

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Inner_141143790
{
    Payload_1413832F0 tPayload;     // 0x10
    char pad[0x50 - 0x20];
    void* pContext;                 // 0x50

    Inner_141143790(const Inner_141143790& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_141143790
{
    void* pValue;                   // 0x08
    Inner_141143790 tInner;         // 0x10

    Captures_141143790(const Captures_141143790& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_141143790
{
    void** pVtbl;
    Captures_141143790 tCaptures;
};

// 0x0000000141143790
Callable_141143790* sub_0000000141143790(const Callable_141143790* pThis, Callable_141143790* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141143790(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417C5B40;
    return pWhere;
}
