// Protobuf-style constructor: an empty name string, a registration call, two string fields set to the shared empty
// string, cleared fields, and the has-bits cleared last.
extern const char g_0000000141806560[];   // 0x0000000141806560
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_1413D0EA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413D0EA0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413D0EA0
{
    const void* pVtbl;

    Base_1413D0EA0() { pVtbl = g_0000000141806560; }
};

struct Object_1413D0EA0 : Base_1413D0EA0
{
    String_1413D0EA0 tName;                 // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pText38;         // 0x38
    ProtoString_1413B9650* pText40;         // 0x40
    void* pUnk48;                           // 0x48
    bool bUnk50;                            // 0x50

    Object_1413D0EA0();
};

// 0x00000001413D0EA0
Object_1413D0EA0::Object_1413D0EA0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pText38 = pEmpty;
    pText40 = pEmpty;
    bUnk50 = false;
    pUnk48 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
