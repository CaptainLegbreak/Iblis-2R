extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// A message constructor: clears its pointer and repeated-field members, runs the registration call, then points the
// string fields at the shared empty string and clears the plain fields.
extern const char g_00000001416E6B38[];   // 0x00000001416E6B38

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Repeated_141147200
{
    void* pArena;                   // 0x00
    unsigned long long nSizes;      // 0x08
    int nRep;                       // 0x10

    Repeated_141147200() : pArena(nullptr), nSizes(0), nRep(0) {}
};

struct Base_141147200
{
    const void* pVtbl;

    Base_141147200() { pVtbl = g_00000001416E6B38; }
};

struct Message_141147200 : Base_141147200
{
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    Repeated_141147200 tRepeated;           // 0x20
    void* p38;                              // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    ProtoString_14132B2C0* pString58;       // 0x58
    ProtoString_14132B2C0* pString60;       // 0x60
    ProtoString_14132B2C0* pString68;       // 0x68
    ProtoString_14132B2C0* pString70;       // 0x70
    bool b78;                               // 0x78

    Message_141147200();
};

// 0x0000000141147200
Message_141147200::Message_141147200()
    : pMetadata(nullptr), p48(nullptr), p50(nullptr)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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
