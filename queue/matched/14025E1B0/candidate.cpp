// The virtual copy of a callable whose captured state is a large object and one extra pointer.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014163DCD0[];   // 0x000000014163DCD0

struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Capture_14025E1B0
{
    Payload_14025E1B0 tPayload;                    // 0x00
    void* pExtra;                           // 0xB8
};

struct FuncBase_14025E1B0
{
    void** pVtbl;

    FuncBase_14025E1B0() { pVtbl = g_000000014162B7F8; }
};

struct Callable_14025E1B0 : FuncBase_14025E1B0
{
    Capture_14025E1B0 tCapture;                   // 0x08

    Callable_14025E1B0(const Capture_14025E1B0& tSrc) : tCapture(tSrc) { pVtbl = g_000000014163DCD0; }
};

// 0x000000014025E1B0
Callable_14025E1B0* sub_000000014025E1B0(const Callable_14025E1B0* pThis, Callable_14025E1B0* pWhere)
{
    const Capture_14025E1B0& tSrc = pThis->tCapture;
    pWhere->Callable_14025E1B0::Callable_14025E1B0(tSrc);
    return pWhere;
}
