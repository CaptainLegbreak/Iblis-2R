typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
// Builds the callable at pWhere from its captures: base vtable, the first capture copied, the embedded message
// default-constructed and then copied from the source with 0x1411E16D0, the last capture by its own copy
// constructor, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D9CA0[];   // 0x00000001417D9CA0
extern void* g_00000001417BE928[];   // 0x00000001417BE928
struct Message_00000001411E16D0
{
    void MergeFrom(const Message_00000001411E16D0& from);   // 0x00000001411E16D0
};
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct Message_14110F2B0
{
    void** pVtbl;   // 0x00
    void* apData[4];   // 0x08
};
struct Captures_14110F2B0
{
    void* pContext;   // 0x00
    char aMessage[0x28];   // 0x08
    Payload_14113D830 tTail;   // 0x30
};
struct Callable_14110F2B0
{
    void** pVtbl;   // 0x00
    void* pContext;   // 0x08
    Message_14110F2B0 tMessage;   // 0x10
    Payload_14113D830 tTail;   // 0x38
};
// 0x000000014110F2B0
Callable_14110F2B0* sub_000000014110F2B0(Callable_14110F2B0* pWhere, const Captures_14110F2B0* pCaptures)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pCaptures->pContext;
    Message_14110F2B0* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = g_00000001417D9CA0;
    pMessage->apData[0] = 0;
    pMessage->apData[1] = 0;
    pMessage->apData[2] = 0;
    pMessage->apData[3] = 0;
    ((Message_00000001411E16D0*)pMessage)->MergeFrom(*(const Message_00000001411E16D0*)pCaptures->aMessage);
    new (&pWhere->tTail) Payload_14113D830(pCaptures->tTail);
    pWhere->pVtbl = g_00000001417BE928;
    return pWhere;
}
