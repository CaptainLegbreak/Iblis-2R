extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417597B8[];   // 0x00000001417597B8

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct FuncBase_140854760
{
    void** pVtbl;

    FuncBase_140854760() { pVtbl = g_0000000141717548; }
};

struct Callable_140854760 : FuncBase_140854760
{
    Payload_1402A5F60 tPayload;

    Callable_140854760(const Payload_1402A5F60& tSrc) : tPayload(tSrc) { pVtbl = g_00000001417597B8; }
};

// 0x0000000140854760
Callable_140854760* sub_0000000140854760(const Callable_140854760* pThis, Callable_140854760* pWhere)
{
    pWhere->Callable_140854760::Callable_140854760(pThis->tPayload);
    return pWhere;
}
