// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8238[];   // 0x00000001416D8238

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Inner_1410B9190
{
    Payload_1412F4B00 tPayload;     // 0x10
    char pad[0x48 - 0x20];
    void* pContext;                 // 0x48

    Inner_1410B9190(const Inner_1410B9190& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_1410B9190
{
    void* pValue;                   // 0x08
    Inner_1410B9190 tInner;         // 0x10

    Captures_1410B9190(const Captures_1410B9190& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_1410B9190
{
    void** pVtbl;
    Captures_1410B9190 tCaptures;
};

// 0x00000001410B9190
Callable_1410B9190* sub_00000001410B9190(const Callable_1410B9190* pThis, Callable_1410B9190* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1410B9190(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D8238;
    return pWhere;
}
