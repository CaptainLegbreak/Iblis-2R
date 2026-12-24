// 0x0000000141490170  lane 2r-djd1
// Protobuf-style constructor: an empty name string, a registration call, string fields set to the shared empty
// string, cleared fields, and the has-bits cleared last.
extern const char g_0000000141734318[];   // 0x0000000141734318
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_141490170
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141490170()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141490170
{
    const void* pVtbl;

    Base_141490170() { pVtbl = g_0000000141734318; }
};

struct Object_141490170 : Base_141490170
{
    String_141490170 tName;                 // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pText38;         // 0x38
    ProtoString_14132B2C0* pText40;         // 0x40
    ProtoString_14132B2C0* pText48;         // 0x48
    ProtoString_14132B2C0* pText50;         // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60

    Object_141490170();
};

// 0x0000000141490170
Object_141490170::Object_141490170()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    pText38 = pEmpty;
    pText40 = pEmpty;
    pText48 = pEmpty;
    pText50 = pEmpty;
    pUnk58 = nullptr;
    pUnk60 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
