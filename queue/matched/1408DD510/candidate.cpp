extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141671088[];   // 0x0000000141671088

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1408DD510
{
    void** pVtbl;

    FuncBase_1408DD510() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1408DD510 : FuncBase_1408DD510
{
    Payload_14025E210 tPayload;

    Callable_1408DD510(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_0000000141671088; }
};

// 0x00000001408DD510
Callable_1408DD510* sub_00000001408DD510(const Callable_1408DD510* pThis, Callable_1408DD510* pWhere)
{
    pWhere->Callable_1408DD510::Callable_1408DD510(pThis->tPayload);
    return pWhere;
}
