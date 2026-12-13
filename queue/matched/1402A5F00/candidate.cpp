// The virtual copy of a callable whose captured state is a large object and one extra pointer.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014172A100[];   // 0x000000014172A100

struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Capture_1402A5F00
{
    Payload_1402A5F00 tPayload;                    // 0x00
    void* pExtra;                           // 0xB8
};

struct FuncBase_1402A5F00
{
    void** pVtbl;

    FuncBase_1402A5F00() { pVtbl = g_0000000141717548; }
};

struct Callable_1402A5F00 : FuncBase_1402A5F00
{
    Capture_1402A5F00 tCapture;                   // 0x08

    Callable_1402A5F00(const Capture_1402A5F00& tSrc) : tCapture(tSrc) { pVtbl = g_000000014172A100; }
};

// 0x00000001402A5F00
Callable_1402A5F00* sub_00000001402A5F00(const Callable_1402A5F00* pThis, Callable_1402A5F00* pWhere)
{
    const Capture_1402A5F00& tSrc = pThis->tCapture;
    pWhere->Callable_1402A5F00::Callable_1402A5F00(tSrc);
    return pWhere;
}
