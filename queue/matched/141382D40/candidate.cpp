extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_000000014171F448[];   // 0x000000014171F448

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_141382D40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141382D40()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141382D40
{
    const void* pVtbl;

    Base_141382D40() { pVtbl = (const char*)g_000000014171F448; }
};

struct Object_141382D40 : Base_141382D40
{
    String_141382D40 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    ProtoString_14132B2C0* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    int nUnk50;   // 0x50

    Object_141382D40();
};

// 0x0000000141382D40
Object_141382D40::Object_141382D40()
    : pUnk40(nullptr), pUnk48(nullptr), nUnk50(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    pUnk38 = pEmpty;
    memset(aHasBits, 0, sizeof(aHasBits));
}
