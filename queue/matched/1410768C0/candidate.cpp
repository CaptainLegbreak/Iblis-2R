extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3CA0[];   // 0x00000001416F3CA0
extern void* g_00000001416D0848[];   // 0x00000001416D0848

struct Message_1411A2EC0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    ProtoString_14132B2C0* pA;              // 0x20
    ProtoString_14132B2C0* pB;              // 0x28

    void MergeFrom(const Message_1411A2EC0* pFrom);   // 0x00000001411A2EC0
};

struct Bound_1410768C0
{
    unsigned long long nId;                 // 0x00
    void* pOwner;                           // 0x08
    Message_1411A2EC0 tMessage;             // 0x10
    void* pTail;                            // 0x40
};
struct Event_1410768C0
{
    void** pVTable;                         // 0x00
    Bound_1410768C0 tBound;                       // 0x08
};

__forceinline void CopyBound_1410768C0(Bound_1410768C0* pTo, const Bound_1410768C0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->pOwner = pFrom->pOwner;
    Message_1411A2EC0* pMessage = &pTo->tMessage;
    pMessage->pVtbl = g_00000001416F3CA0;
    pMessage->pMetadata = nullptr;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pMessage->nCachedSize = 0;
    pMessage->pA = pEmpty;
    pMessage->pB = pEmpty;
    pMessage->n18 = 0;
    pMessage->n1C = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->MergeFrom(&pFrom->tMessage);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, a pointer, the message and a tail pointer, then sets the final vtable.
// 0x00000001410768C0
Event_1410768C0* sub_00000001410768C0(Event_1410768C0* pEvent, const Bound_1410768C0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1410768C0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D0848;
    return pEvent;
}
