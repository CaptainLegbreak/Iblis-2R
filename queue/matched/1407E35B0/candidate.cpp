extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C618[];   // 0x000000014166C618

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct FuncBase_1407E35B0
{
    void** pVtbl;

    FuncBase_1407E35B0() { pVtbl = g_000000014162B7F8; }
};

struct Callable_1407E35B0 : FuncBase_1407E35B0
{
    Payload_14025E210 tPayload;

    Callable_1407E35B0(const Payload_14025E210& tSrc) : tPayload(tSrc) { pVtbl = g_000000014166C618; }
};

// 0x00000001407E35B0
Callable_1407E35B0* sub_00000001407E35B0(const Callable_1407E35B0* pThis, Callable_1407E35B0* pWhere)
{
    pWhere->Callable_1407E35B0::Callable_1407E35B0(pThis->tPayload);
    return pWhere;
}
