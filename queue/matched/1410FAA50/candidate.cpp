extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E1380[];   // 0x00000001417E1380
extern void* g_00000001417BDE58[];   // 0x00000001417BDE58

struct Message_141227730
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    ProtoString_1413B9650* pA;              // 0x20
    ProtoString_1413B9650* pB;              // 0x28

    void MergeFrom(const Message_141227730* pFrom);   // 0x0000000141227730
};

struct Bound_1410FAA50
{
    unsigned long long nId;                 // 0x00
    void* pOwner;                           // 0x08
    Message_141227730 tMessage;             // 0x10
    void* pTail;                            // 0x40
};

struct Event_1410FAA50
{
    void** pVTable;                         // 0x00
    Bound_1410FAA50 tBound;                       // 0x08
};

__forceinline void CopyBound_1410FAA50(Bound_1410FAA50* pTo, const Bound_1410FAA50* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->pOwner = pFrom->pOwner;
    Message_141227730* pMessage = &pTo->tMessage;
    pMessage->pVtbl = g_00000001417E1380;
    pMessage->pMetadata = nullptr;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pMessage->nCachedSize = 0;
    pMessage->pA = pEmpty;
    pMessage->pB = pEmpty;
    pMessage->n18 = 0;
    pMessage->n1C = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->MergeFrom(&pFrom->tMessage);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, a pointer, the message and a tail pointer.
// 0x00000001410FAA50
Event_1410FAA50* sub_00000001410FAA50(const Event_1410FAA50* pThis, Event_1410FAA50* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_1410FAA50(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BDE58;
    return pWhere;
}
