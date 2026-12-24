extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416EC010[];   // 0x00000001416EC010
extern void* g_00000001416D1080[];   // 0x00000001416D1080
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t, void* pWhere) noexcept { return pWhere; }

struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct Message_0000000141166BB0
{
    void MergeFrom(const Message_0000000141166BB0& from);   // 0x0000000141166BB0
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Bound_14108B9D0
{
    void* pTarget;                          // 0x00
    Message_0000000141166BB0 tMessage;             // 0x08
    Payload_1410B91F0 tPayload;             // 0x38
};

struct Callable_14108B9D0
{
    void** pVtbl;                           // 0x00
    void* pTarget;                          // 0x08
    Message_0000000141166BB0 tMessage;             // 0x10
    Payload_1410B91F0 tPayload;             // 0x40
};

// Constructs the callable in pWhere from the bound target, message copy and the payload at +0x38.
// 0x000000014108B9D0
Callable_14108B9D0* sub_000000014108B9D0(Callable_14108B9D0* pWhere, const Bound_14108B9D0* pFrom)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pFrom->pTarget;
    Message_0000000141166BB0* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = g_00000001416EC010;
    pMessage->p08 = 0;
    pMessage->p10 = 0;
    pMessage->p18 = 0;
    pMessage->p20 = 0;
    pMessage->p28 = 0;
    pMessage->MergeFrom(*(const Message_0000000141166BB0*)(&pFrom->tMessage));
    new (&pWhere->tPayload) Payload_1410B91F0(pFrom->tPayload);
    pWhere->pVtbl = g_00000001416D1080;
    return pWhere;
}
