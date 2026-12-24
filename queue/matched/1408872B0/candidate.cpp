extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166ECD0[];   // 0x000000014166ECD0

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1408872B0
{
    void** pVtbl;

    FuncBase_1408872B0() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1408872B0 : FuncBase_1408872B0
{
    Payload_14025E210 tPayload;

    Callable_1408872B0(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_000000014166ECD0; }
};

// 0x00000001408872B0
Callable_1408872B0* sub_00000001408872B0(const Callable_1408872B0* pThis, Callable_1408872B0* pWhere)
{
    pWhere->Callable_1408872B0::Callable_1408872B0(pThis->tPayload);
    return pWhere;
}
