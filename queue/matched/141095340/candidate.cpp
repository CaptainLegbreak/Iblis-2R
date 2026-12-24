extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

extern const char g_00000001416E77F8[];   // 0x00000001416E77F8
extern void* g_00000001416E7928[];   // 0x00000001416E7928

struct Message_0000000141151610
{
    const void* pVtbl;                     // 0x00
    void* pInternalMetadata;               // 0x08
    unsigned long long nHasBits;           // 0x10
    unsigned long long f_18;               // 0x18
    unsigned int f_20;                     // 0x20

    Message_0000000141151610(const Message_0000000141151610& from)
    {
        pVtbl = g_00000001416E77F8;
        pInternalMetadata = nullptr;
        nHasBits = 0;
        f_18 = 0;
        f_20 = 0;
        MergeFrom(from);
    }

    void MergeFrom(const Message_0000000141151610& from);   // 0x0000000141151610
};

struct Message_0000000141150EB0
{
    const void* pVtbl;                     // 0x00
    void* pInternalMetadata;               // 0x08
    unsigned aHasBits[1];                  // 0x10
    int nCachedSize;                       // 0x14
    unsigned long long f_18;               // 0x18
    ProtoString_14132B2C0* pName;          // 0x20
    unsigned long long f_28;               // 0x28
    unsigned long long f_30;               // 0x30
    unsigned long long f_38;               // 0x38
    unsigned int f_40;                     // 0x40
    unsigned long long f_48;               // 0x48

    Message_0000000141150EB0(const Message_0000000141150EB0& from)
    {
        pVtbl = g_00000001416E7928;
        pInternalMetadata = nullptr;
        f_30 = 0;
        f_38 = 0;
        f_40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        pName = pEmpty;
        f_18 = 0;
        f_28 = 0;
        f_48 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    void MergeFrom(const Message_0000000141150EB0& from);   // 0x0000000141150EB0
};

struct Pair_0000000141095340
{
    Message_0000000141151610 tFirst;       // 0x00
    Message_0000000141150EB0 tSecond;      // 0x28

    Pair_0000000141095340(const Pair_0000000141095340& from);
};

// Copies both messages of the pair, each cleared first and then merged from the source.
// 0x0000000141095340
Pair_0000000141095340::Pair_0000000141095340(const Pair_0000000141095340& from)
    : tFirst(from.tFirst), tSecond(from.tSecond)
{
}
