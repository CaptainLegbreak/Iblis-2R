// A message constructor: an empty name string, cleared fields, the empty-string setup call, then the string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141723FF8[];   // 0x0000000141723FF8

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1413992A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413992A0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413992A0
{
    const void* pVtbl;

    Base_1413992A0() { pVtbl = g_0000000141723FF8; }
};

struct Object_1413992A0 : Base_1413992A0
{
    String_1413992A0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    ProtoString_14132B2C0* pThird;          // 0x48
    void* pUnk50;                           // 0x50
    void* pUnk58;                           // 0x58
    int nUnk60;                             // 0x60
    int nUnk64;                             // 0x64
    int nUnk68;                             // 0x68

    Object_1413992A0();
};

// 0x00000001413992A0
Object_1413992A0::Object_1413992A0()
    : pUnk50(nullptr), pUnk58(nullptr), nUnk60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
    pThird = pEmpty;
    nUnk68 = 0;
}
