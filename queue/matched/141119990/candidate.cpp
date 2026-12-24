extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

extern const char g_00000001417D4FC0[];   // 0x00000001417D4FC0
extern void* g_00000001417D4D30[];   // 0x00000001417D4D30

struct Message_00000001411D5DE0
{
    const void* pVtbl;                     // 0x00
    void* pInternalMetadata;               // 0x08
    unsigned long long nHasBits;           // 0x10
    unsigned long long f_18;               // 0x18
    unsigned int f_20;                     // 0x20

    Message_00000001411D5DE0(const Message_00000001411D5DE0& from)
    {
        pVtbl = g_00000001417D4FC0;
        pInternalMetadata = nullptr;
        nHasBits = 0;
        f_18 = 0;
        f_20 = 0;
        MergeFrom(from);
    }

    void MergeFrom(const Message_00000001411D5DE0& from);   // 0x00000001411D5DE0
};

struct Message_00000001411D5680
{
    const void* pVtbl;                     // 0x00
    void* pInternalMetadata;               // 0x08
    unsigned aHasBits[1];                  // 0x10
    int nCachedSize;                       // 0x14
    unsigned long long f_18;               // 0x18
    ProtoString_1413B9650* pName;          // 0x20
    unsigned long long f_28;               // 0x28
    unsigned long long f_30;               // 0x30
    unsigned long long f_38;               // 0x38
    unsigned int f_40;                     // 0x40
    unsigned long long f_48;               // 0x48

    Message_00000001411D5680(const Message_00000001411D5680& from)
    {
        pVtbl = g_00000001417D4D30;
        pInternalMetadata = nullptr;
        f_30 = 0;
        f_38 = 0;
        f_40 = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        pName = pEmpty;
        f_18 = 0;
        f_28 = 0;
        f_48 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    void MergeFrom(const Message_00000001411D5680& from);   // 0x00000001411D5680
};

struct Pair_0000000141119990
{
    Message_00000001411D5DE0 tFirst;       // 0x00
    Message_00000001411D5680 tSecond;      // 0x28

    Pair_0000000141119990(const Pair_0000000141119990& from);
};

// Copies both messages of the pair, each cleared first and then merged from the source.
// 0x0000000141119990
Pair_0000000141119990::Pair_0000000141119990(const Pair_0000000141119990& from)
    : tFirst(from.tFirst), tSecond(from.tSecond)
{
}
