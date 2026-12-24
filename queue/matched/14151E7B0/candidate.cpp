// 0x000000014151E7B0  lane 2r-djd1
// Protobuf-style constructor: an empty name string, a registration call, string fields set to the shared empty
// string, cleared fields, and the has-bits cleared last.
extern const char g_0000000141820FB8[];   // 0x0000000141820FB8
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_14151E7B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151E7B0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151E7B0
{
    const void* pVtbl;

    Base_14151E7B0() { pVtbl = g_0000000141820FB8; }
};

struct Object_14151E7B0 : Base_14151E7B0
{
    String_14151E7B0 tName;                 // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pText38;         // 0x38
    ProtoString_1413B9650* pText40;         // 0x40
    ProtoString_1413B9650* pText48;         // 0x48
    ProtoString_1413B9650* pText50;         // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60

    Object_14151E7B0();
};

// 0x000000014151E7B0
Object_14151E7B0::Object_14151E7B0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pText38 = pEmpty;
    pText40 = pEmpty;
    pText48 = pEmpty;
    pText50 = pEmpty;
    pUnk58 = nullptr;
    pUnk60 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
