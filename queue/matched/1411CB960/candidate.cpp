extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// A message constructor: clears its pointer and repeated-field members, runs the registration call, then points the
// string fields at the shared empty string and clears the plain fields.
extern const char g_00000001417D4090[];   // 0x00000001417D4090

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Repeated_1411CB960
{
    void* pArena;                   // 0x00
    unsigned long long nSizes;      // 0x08
    int nRep;                       // 0x10

    Repeated_1411CB960() : pArena(nullptr), nSizes(0), nRep(0) {}
};

struct Base_1411CB960
{
    const void* pVtbl;

    Base_1411CB960() { pVtbl = g_00000001417D4090; }
};

struct Message_1411CB960 : Base_1411CB960
{
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    Repeated_1411CB960 tRepeated;           // 0x20
    void* p38;                              // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    ProtoString_1413B9650* pString58;       // 0x58
    ProtoString_1413B9650* pString60;       // 0x60
    ProtoString_1413B9650* pString68;       // 0x68
    ProtoString_1413B9650* pString70;       // 0x70
    bool b78;                               // 0x78

    Message_1411CB960();
};

// 0x00000001411CB960
Message_1411CB960::Message_1411CB960()
    : pMetadata(nullptr), p48(nullptr), p50(nullptr)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    pString40 = pEmpty;
    pString58 = pEmpty;
    pString60 = pEmpty;
    pString68 = pEmpty;
    pString70 = pEmpty;
    p38 = nullptr;
    p18 = nullptr;
    b78 = false;
}
