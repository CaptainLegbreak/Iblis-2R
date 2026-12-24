extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417E1380[];   // 0x00000001417E1380

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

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

struct Entry_14113AF80
{
    Message_141227730 tMessage;             // 0x00
    Payload_1413832F0 tPayload;             // 0x30
    char unk0x40[0x58 - 0x40];
    int n58;                                // 0x58
    bool b5C;                               // 0x5C
};

// Copy-constructs the entry: a fresh message merged from the source, then the payload, an int and a flag.
// 0x000000014113AF80
Entry_14113AF80* sub_000000014113AF80(Entry_14113AF80* pTo, const Entry_14113AF80* pFrom)
{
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
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    pTo->n58 = pFrom->n58;
    pTo->b5C = pFrom->b5C;
    return pTo;
}
