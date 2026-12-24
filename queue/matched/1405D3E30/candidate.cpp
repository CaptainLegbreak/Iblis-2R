extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164FB28[];   // 0x000000014164FB28

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1405D3E30
{
    void** pVtbl;

    FuncBase_1405D3E30() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1405D3E30 : FuncBase_1405D3E30
{
    Payload_14025E210 tPayload;

    Callable_1405D3E30(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_000000014164FB28; }
};

// 0x00000001405D3E30
Callable_1405D3E30* sub_00000001405D3E30(const Callable_1405D3E30* pThis, Callable_1405D3E30* pWhere)
{
    pWhere->Callable_1405D3E30::Callable_1405D3E30(pThis->tPayload);
    return pWhere;
}
