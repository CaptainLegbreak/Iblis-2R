extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D9308[];   // 0x00000001417D9308
extern void* g_00000001417BEA48[];   // 0x00000001417BEA48
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t, void* pWhere) noexcept { return pWhere; }

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct Message_00000001411EB3F0
{
    void MergeFrom(const Message_00000001411EB3F0& from);   // 0x00000001411EB3F0
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Bound_14110FDB0
{
    void* pTarget;                          // 0x00
    Message_00000001411EB3F0 tMessage;             // 0x08
    Payload_14113D830 tPayload;             // 0x38
};

struct Callable_14110FDB0
{
    void** pVtbl;                           // 0x00
    void* pTarget;                          // 0x08
    Message_00000001411EB3F0 tMessage;             // 0x10
    Payload_14113D830 tPayload;             // 0x40
};

// Constructs the callable in pWhere from the bound target, message copy and the payload at +0x38.
// 0x000000014110FDB0
Callable_14110FDB0* sub_000000014110FDB0(Callable_14110FDB0* pWhere, const Bound_14110FDB0* pFrom)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pFrom->pTarget;
    Message_00000001411EB3F0* pMessage = &pWhere->tMessage;
    pMessage->pVtbl = g_00000001417D9308;
    pMessage->p08 = 0;
    pMessage->p10 = 0;
    pMessage->p18 = 0;
    pMessage->p20 = 0;
    pMessage->p28 = 0;
    pMessage->MergeFrom(*(const Message_00000001411EB3F0*)(&pFrom->tMessage));
    new (&pWhere->tPayload) Payload_14113D830(pFrom->tPayload);
    pWhere->pVtbl = g_00000001417BEA48;
    return pWhere;
}
