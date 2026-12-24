extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417246E0[];   // 0x00000001417246E0

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_14139FA60
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14139FA60()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14139FA60
{
    const void* pVtbl;

    Base_14139FA60() { pVtbl = g_00000001417246E0; }
};

struct Object_14139FA60 : Base_14139FA60
{
    String_14139FA60 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    ProtoString_14132B2C0* pUnk40;   // 0x40
    int nUnk48;   // 0x48

    Object_14139FA60();
};

// 0x000000014139FA60
Object_14139FA60::Object_14139FA60()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    pUnk40 = pEmpty;
    nUnk48 = 0;
    pUnk38 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
