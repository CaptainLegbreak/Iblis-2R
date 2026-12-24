extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166F968[];   // 0x000000014166F968

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1408B0C20
{
    void** pVtbl;

    FuncBase_1408B0C20() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1408B0C20 : FuncBase_1408B0C20
{
    Payload_14025E210 tPayload;

    Callable_1408B0C20(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_000000014166F968; }
};

// 0x00000001408B0C20
Callable_1408B0C20* sub_00000001408B0C20(const Callable_1408B0C20* pThis, Callable_1408B0C20* pWhere)
{
    pWhere->Callable_1408B0C20::Callable_1408B0C20(pThis->tPayload);
    return pWhere;
}
