// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8208[];   // 0x00000001416D8208

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Inner_1410B9250
{
    Payload_1412F4B00 tPayload;     // 0x10
    char pad[0x40 - 0x20];
    void* pContext;                 // 0x40

    Inner_1410B9250(const Inner_1410B9250& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_1410B9250
{
    void* pValue;                   // 0x08
    Inner_1410B9250 tInner;         // 0x10

    Captures_1410B9250(const Captures_1410B9250& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_1410B9250
{
    void** pVtbl;
    Captures_1410B9250 tCaptures;
};

// 0x00000001410B9250
Callable_1410B9250* sub_00000001410B9250(const Callable_1410B9250* pThis, Callable_1410B9250* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1410B9250(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D8208;
    return pWhere;
}
