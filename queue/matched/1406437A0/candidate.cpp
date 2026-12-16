extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014173C760[];   // 0x000000014173C760

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct FuncBase_1406437A0
{
    void** pVtbl;

    FuncBase_1406437A0() { pVtbl = g_0000000141717548; }
};

struct Callable_1406437A0 : FuncBase_1406437A0
{
    Payload_1402A5F60 tPayload;

    Callable_1406437A0(const Payload_1402A5F60& tSrc) : tPayload(tSrc) { pVtbl = g_000000014173C760; }
};

// 0x00000001406437A0
Callable_1406437A0* sub_00000001406437A0(const Callable_1406437A0* pThis, Callable_1406437A0* pWhere)
{
    pWhere->Callable_1406437A0::Callable_1406437A0(pThis->tPayload);
    return pWhere;
}
