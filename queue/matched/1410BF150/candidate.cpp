// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8538[];   // 0x00000001416D8538

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Inner_1410BF150
{
    Payload_1412F4B00 tPayload;     // 0x10
    char pad[0x50 - 0x20];
    void* pContext;                 // 0x50

    Inner_1410BF150(const Inner_1410BF150& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_1410BF150
{
    void* pValue;                   // 0x08
    Inner_1410BF150 tInner;         // 0x10

    Captures_1410BF150(const Captures_1410BF150& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_1410BF150
{
    void** pVtbl;
    Captures_1410BF150 tCaptures;
};

// 0x00000001410BF150
Callable_1410BF150* sub_00000001410BF150(const Callable_1410BF150* pThis, Callable_1410BF150* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1410BF150(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D8538;
    return pWhere;
}
