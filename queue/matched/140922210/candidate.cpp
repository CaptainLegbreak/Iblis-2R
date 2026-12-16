extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175CB68[];   // 0x000000014175CB68

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct FuncBase_140922210
{
    void** pVtbl;

    FuncBase_140922210() { pVtbl = g_0000000141717548; }
};

struct Callable_140922210 : FuncBase_140922210
{
    Payload_1402A5F60 tPayload;

    Callable_140922210(const Payload_1402A5F60& tSrc) : tPayload(tSrc) { pVtbl = g_000000014175CB68; }
};

// 0x0000000140922210
Callable_140922210* sub_0000000140922210(const Callable_140922210* pThis, Callable_140922210* pWhere)
{
    pWhere->Callable_140922210::Callable_140922210(pThis->tPayload);
    return pWhere;
}
