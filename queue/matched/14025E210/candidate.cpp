// The virtual copy of a callable whose captured state is a large object and one extra pointer.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014163DCD0[];   // 0x000000014163DCD0

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Capture_14025E210
{
    Payload_14025E210 tPayload;                    // 0x00
    void* pExtra;                           // 0xB8
};

struct FuncBase_14025E210
{
    void** pVtbl;

    FuncBase_14025E210() { pVtbl = g_000000014162B7F8; }
};

struct Callable_14025E210 : FuncBase_14025E210
{
    Capture_14025E210 tCapture;                   // 0x08

    Callable_14025E210(const Capture_14025E210& tSrc) : tCapture(tSrc) { pVtbl = g_000000014163DCD0; }
};

// 0x000000014025E210
Callable_14025E210* sub_000000014025E210(const Callable_14025E210* pThis, Callable_14025E210* pWhere)
{
    const Capture_14025E210& tSrc = pThis->tCapture;
    pWhere->Callable_14025E210::Callable_14025E210(tSrc);
    return pWhere;
}
