// A message constructor: an empty name string, the empty-string setup call, two string fields pointed at the shared empty string, then cleared scalar fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141724420[];   // 0x0000000141724420

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_14139CDA0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14139CDA0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14139CDA0
{
    const void* pVtbl;

    Base_14139CDA0() { pVtbl = g_0000000141724420; }
};

struct Object_14139CDA0 : Base_14139CDA0
{
    String_14139CDA0 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    ProtoString_14132B2C0* pFirst;          // 0x48
    ProtoString_14132B2C0* pSecond;         // 0x50

    Object_14139CDA0();
};

// 0x000000014139CDA0
Object_14139CDA0::Object_14139CDA0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pFirst = pEmpty;
    pSecond = pEmpty;
    nCachedSize = 0;
    n38 = 0;
    n3C = 0;
    n40 = 0;
    n44 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
