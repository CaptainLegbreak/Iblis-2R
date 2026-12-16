extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E270[];   // 0x000000014175E270

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct FuncBase_14094EE40
{
    void** pVtbl;

    FuncBase_14094EE40() { pVtbl = g_0000000141717548; }
};

struct Callable_14094EE40 : FuncBase_14094EE40
{
    Payload_1402A5F60 tPayload;

    Callable_14094EE40(const Payload_1402A5F60& tSrc) : tPayload(tSrc) { pVtbl = g_000000014175E270; }
};

// 0x000000014094EE40
Callable_14094EE40* sub_000000014094EE40(const Callable_14094EE40* pThis, Callable_14094EE40* pWhere)
{
    pWhere->Callable_14094EE40::Callable_14094EE40(pThis->tPayload);
    return pWhere;
}
