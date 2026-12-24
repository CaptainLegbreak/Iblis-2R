typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
// The callable's virtual copy into pWhere: base vtable, the first capture copied, the embedded message
// default-constructed and then copied with 0x141164EF0, the last capture by its own copy constructor, then the
// derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416ECFB0[];   // 0x00000001416ECFB0
extern void* g_00000001416D14D0[];   // 0x00000001416D14D0
struct Message_0000000141164EF0
{
    void MergeFrom(const Message_0000000141164EF0& from);   // 0x0000000141164EF0
};
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
struct Message_141089770
{
    const void* pVtbl;   // 0x00
    void* apData[4];   // 0x08
};
struct Callable_141089770
{
    void** pVtbl;   // 0x00
    void* pContext;   // 0x08
    Message_141089770 tMessage;   // 0x10
    Payload_1412F4B00 tTail;   // 0x38
};
// 0x0000000141089770
Callable_141089770* sub_0000000141089770(const Callable_141089770* pThis, Callable_141089770* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Message_141089770* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = (char*)g_00000001416ECFB0;
    pMessage->apData[0] = 0;
    pMessage->apData[1] = 0;
    pMessage->apData[2] = 0;
    pMessage->apData[3] = 0;
    ((Message_0000000141164EF0*)pMessage)->MergeFrom(*(const Message_0000000141164EF0*)(&pThis->tMessage));
    new (&pWhere->tTail) Payload_1412F4B00(pThis->tTail);
    pWhere->pVtbl = g_00000001416D14D0;
    return pWhere;
}
