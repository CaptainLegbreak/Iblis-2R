// A message constructor: an empty name string, cleared fields, the empty-string setup call, then two string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_00000001417240F8[];   // 0x00000001417240F8

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_14139A0F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14139A0F0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14139A0F0
{
    const void* pVtbl;

    Base_14139A0F0() { pVtbl = g_00000001417240F8; }
};

struct Object_14139A0F0 : Base_14139A0F0
{
    String_14139A0F0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    void* pUnk48;                           // 0x48
    void* pUnk50;                           // 0x50
    int nUnk58;                             // 0x58

    Object_14139A0F0();
};

// 0x000000014139A0F0
Object_14139A0F0::Object_14139A0F0()
    : pUnk48(nullptr), pUnk50(nullptr), nUnk58(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
}
