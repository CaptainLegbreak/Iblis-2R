extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416F3CA0[];   // 0x00000001416F3CA0

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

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

struct Entry_1410B6940
{
    Message_1411A2EC0 tMessage;             // 0x00
    Payload_1412F4B00 tPayload;             // 0x30
    char unk0x40[0x58 - 0x40];
    int n58;                                // 0x58
    bool b5C;                               // 0x5C
};

// Copy-constructs the entry: a fresh message merged from the source, then the payload, an int and a flag.
// 0x00000001410B6940
Entry_1410B6940* sub_00000001410B6940(Entry_1410B6940* pTo, const Entry_1410B6940* pFrom)
{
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
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    pTo->n58 = pFrom->n58;
    pTo->b5C = pFrom->b5C;
    return pTo;
}
