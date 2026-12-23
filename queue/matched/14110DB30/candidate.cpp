typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
// The callable's virtual copy into pWhere: base vtable, the first capture copied, the embedded message
// default-constructed and then copied with 0x1411E9730, the last capture by its own copy constructor, then the
// derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417DA210[];   // 0x00000001417DA210
extern void* g_00000001417BEEC8[];   // 0x00000001417BEEC8
struct Message_00000001411E9730
{
    void MergeFrom(const Message_00000001411E9730& from);   // 0x00000001411E9730
};
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
struct Message_14110DB30
{
    const void* pVtbl;   // 0x00
    void* apData[4];   // 0x08
};
struct Callable_14110DB30
{
    void** pVtbl;   // 0x00
    void* pContext;   // 0x08
    Message_14110DB30 tMessage;   // 0x10
    Payload_1413832F0 tTail;   // 0x38
};
// 0x000000014110DB30
Callable_14110DB30* sub_000000014110DB30(const Callable_14110DB30* pThis, Callable_14110DB30* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Message_14110DB30* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = (char*)g_00000001417DA210;
    pMessage->apData[0] = 0;
    pMessage->apData[1] = 0;
    pMessage->apData[2] = 0;
    pMessage->apData[3] = 0;
    ((Message_00000001411E9730*)pMessage)->MergeFrom(*(const Message_00000001411E9730*)(&pThis->tMessage));
    new (&pWhere->tTail) Payload_1413832F0(pThis->tTail);
    pWhere->pVtbl = g_00000001417BEEC8;
    return pWhere;
}
