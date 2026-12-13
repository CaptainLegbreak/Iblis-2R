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

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Inner_14113D890
{
    Payload_1413832F0 tPayload;     // 0x10
    char pad[0x40 - 0x20];
    void* pContext;                 // 0x40

    Inner_14113D890(const Inner_14113D890& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_14113D890
{
    void* pValue;                   // 0x08
    Inner_14113D890 tInner;         // 0x10

    Captures_14113D890(const Captures_14113D890& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_14113D890
{
    void** pVtbl;
    Captures_14113D890 tCaptures;
};

// 0x000000014113D890
Callable_14113D890* sub_000000014113D890(const Callable_14113D890* pThis, Callable_14113D890* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14113D890(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417C5810;
    return pWhere;
}
