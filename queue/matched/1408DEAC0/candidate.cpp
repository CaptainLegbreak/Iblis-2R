extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416710E0[];   // 0x00000001416710E0

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1408DEAC0
{
    void** pVtbl;

    FuncBase_1408DEAC0() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1408DEAC0 : FuncBase_1408DEAC0
{
    Payload_14025E210 tPayload;

    Callable_1408DEAC0(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_00000001416710E0; }
};

// 0x00000001408DEAC0
Callable_1408DEAC0* sub_00000001408DEAC0(const Callable_1408DEAC0* pThis, Callable_1408DEAC0* pWhere)
{
    pWhere->Callable_1408DEAC0::Callable_1408DEAC0(pThis->tPayload);
    return pWhere;
}
