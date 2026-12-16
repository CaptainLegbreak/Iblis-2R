extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E2B0[];   // 0x000000014175E2B0

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct FuncBase_1409503F0
{
    void** pVtbl;

    FuncBase_1409503F0() { pVtbl = g_0000000141717548; }
};

struct Callable_1409503F0 : FuncBase_1409503F0
{
    Payload_1402A5F60 tPayload;

    Callable_1409503F0(const Payload_1402A5F60& tSrc) : tPayload(tSrc) { pVtbl = g_000000014175E2B0; }
};

// 0x00000001409503F0
Callable_1409503F0* sub_00000001409503F0(const Callable_1409503F0* pThis, Callable_1409503F0* pWhere)
{
    pWhere->Callable_1409503F0::Callable_1409503F0(pThis->tPayload);
    return pWhere;
}
