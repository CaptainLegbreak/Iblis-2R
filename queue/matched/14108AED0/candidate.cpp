typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
// Builds the callable at pWhere from its captures: base vtable, the first capture copied, the embedded message
// default-constructed and then copied from the source with 0x14115CE90, the last capture by its own copy
// constructor, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416EBD18[];   // 0x00000001416EBD18
extern void* g_00000001416D1170[];   // 0x00000001416D1170
struct Message_000000014115CE90
{
    void MergeFrom(const Message_000000014115CE90& from);   // 0x000000014115CE90
};
struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
struct Message_14108AED0
{
    void** pVtbl;   // 0x00
    void* apData[4];   // 0x08
};
struct Captures_14108AED0
{
    void* pContext;   // 0x00
    char aMessage[0x28];   // 0x08
    Payload_1410B91F0 tTail;   // 0x30
};
struct Callable_14108AED0
{
    void** pVtbl;   // 0x00
    void* pContext;   // 0x08
    Message_14108AED0 tMessage;   // 0x10
    Payload_1410B91F0 tTail;   // 0x38
};
// 0x000000014108AED0
Callable_14108AED0* sub_000000014108AED0(Callable_14108AED0* pWhere, const Captures_14108AED0* pCaptures)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pCaptures->pContext;
    Message_14108AED0* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = g_00000001416EBD18;
    pMessage->apData[0] = 0;
    pMessage->apData[1] = 0;
    pMessage->apData[2] = 0;
    pMessage->apData[3] = 0;
    ((Message_000000014115CE90*)pMessage)->MergeFrom(*(const Message_000000014115CE90*)pCaptures->aMessage);
    new (&pWhere->tTail) Payload_1410B91F0(pCaptures->tTail);
    pWhere->pVtbl = g_00000001416D1170;
    return pWhere;
}
