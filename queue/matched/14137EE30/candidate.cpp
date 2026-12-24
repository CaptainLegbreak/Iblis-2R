extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_000000014171ECB0[];   // 0x000000014171ECB0

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_14137EE30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14137EE30()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14137EE30
{
    const void* pVtbl;

    Base_14137EE30() { pVtbl = g_000000014171ECB0; }
};

struct Object_14137EE30 : Base_14137EE30
{
    String_14137EE30 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    ProtoString_14132B2C0* pUnk48;   // 0x48

    Object_14137EE30();
};

// 0x000000014137EE30
Object_14137EE30::Object_14137EE30()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    pUnk48 = pEmpty;
    pUnk38 = nullptr;
    pUnk40 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
