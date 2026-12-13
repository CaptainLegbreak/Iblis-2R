// The virtual copy of a callable capturing a value, an object and a pointer: base vtable, the captures through their
// copy constructors, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C5840[];   // 0x00000001417C5840

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Inner_14113D7D0
{
    Payload_1413832F0 tPayload;     // 0x10
    char pad[0x48 - 0x20];
    void* pContext;                 // 0x48

    Inner_14113D7D0(const Inner_14113D7D0& other) : tPayload(other.tPayload), pContext(other.pContext) {}
};

struct Captures_14113D7D0
{
    void* pValue;                   // 0x08
    Inner_14113D7D0 tInner;         // 0x10

    Captures_14113D7D0(const Captures_14113D7D0& other) : pValue(other.pValue), tInner(other.tInner) {}
};

struct Callable_14113D7D0
{
    void** pVtbl;
    Captures_14113D7D0 tCaptures;
};

// 0x000000014113D7D0
Callable_14113D7D0* sub_000000014113D7D0(const Callable_14113D7D0* pThis, Callable_14113D7D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14113D7D0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417C5840;
    return pWhere;
}
