// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C5810[];   // 0x00000001417C5810

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct Inner_14113D830
{
    Payload_14113D830 tPayload;     // 0x10
    char pad[0x40 - 0x20];
    void* pContext;                 // 0x40

    Inner_14113D830(const Inner_14113D830& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_14113D830
{
    void* pValue;                   // 0x08
    Inner_14113D830 tInner;         // 0x10

    Captures_14113D830(const Captures_14113D830& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_14113D830
{
    void** pVtbl;
    Captures_14113D830 tCaptures;
};

// 0x000000014113D830
Callable_14113D830* sub_000000014113D830(const Callable_14113D830* pThis, Callable_14113D830* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14113D830(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417C5810;
    return pWhere;
}
