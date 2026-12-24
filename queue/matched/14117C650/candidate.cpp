extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// A message constructor: clears its pointer and repeated-field members, runs the registration call, then points the
// string fields at the shared empty string and clears the plain fields.
extern const char g_00000001417CB438[];   // 0x00000001417CB438

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Repeated_14117C650
{
    void* pArena;                   // 0x00
    unsigned long long nSizes;      // 0x08
    int nRep;                       // 0x10

    Repeated_14117C650() : pArena(nullptr), nSizes(0), nRep(0) {}
};

struct Base_14117C650
{
    const void* pVtbl;

    Base_14117C650() { pVtbl = g_00000001417CB438; }
};

struct Message_14117C650 : Base_14117C650
{
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Repeated_14117C650 tRepeated;           // 0x18
    ProtoString_1413B9650* pString30;       // 0x30
    void* p38;                              // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    void* p50;                              // 0x50
    ProtoString_1413B9650* pString58;       // 0x58
    int n60;                                // 0x60
    bool b64;                               // 0x64
    bool b65;                               // 0x65
    bool b66;                               // 0x66
    ProtoString_1413B9650* pString68;       // 0x68
    ProtoString_1413B9650* pString70;       // 0x70
    void* p78;                              // 0x78

    Message_14117C650();
};

// 0x000000014117C650
Message_14117C650::Message_14117C650()
    : pMetadata(nullptr)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    pString30 = pEmpty;
    pString40 = pEmpty;
    pString48 = pEmpty;
    pString58 = pEmpty;
    pString68 = pEmpty;
    pString70 = pEmpty;
    p38 = nullptr;
    p50 = nullptr;
    b64 = false;
    b65 = false;
    n60 = 0;
    b66 = false;
    p78 = nullptr;
}
