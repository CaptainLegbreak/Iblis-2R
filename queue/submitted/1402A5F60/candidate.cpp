// The virtual copy of a callable whose captured state is a large object and one extra pointer.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014172A100[];   // 0x000000014172A100

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Capture_1402A5F60
{
    Payload_1402A5F60 tPayload;                    // 0x00
    void* pExtra;                           // 0xB8
};

struct FuncBase_1402A5F60
{
    void** pVtbl;

    FuncBase_1402A5F60() { pVtbl = g_0000000141717548; }
};

struct Callable_1402A5F60 : FuncBase_1402A5F60
{
    Capture_1402A5F60 tCapture;                   // 0x08

    Callable_1402A5F60(const Capture_1402A5F60& tSrc) : tCapture(tSrc) { pVtbl = g_000000014172A100; }
};

// 0x00000001402A5F60
Callable_1402A5F60* sub_00000001402A5F60(const Callable_1402A5F60* pThis, Callable_1402A5F60* pWhere)
{
    const Capture_1402A5F60& tSrc = pThis->tCapture;
    pWhere->Callable_1402A5F60::Callable_1402A5F60(tSrc);
    return pWhere;
}
