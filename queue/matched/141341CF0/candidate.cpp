// A message constructor: an empty name string, cleared fields, the empty-string setup call, then one string field pointed at the shared empty string and one cleared.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141719720[];   // 0x0000000141719720

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_141341CF0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141341CF0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141341CF0
{
    const void* pVtbl;

    Base_141341CF0() { pVtbl = g_0000000141719720; }
};

struct Object_141341CF0 : Base_141341CF0
{
    String_141341CF0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48
    ProtoString_14132B2C0* pFirst;          // 0x50
    ProtoString_14132B2C0* pSecond;         // 0x58

    Object_141341CF0();
};

// 0x0000000141341CF0
Object_141341CF0::Object_141341CF0()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = nullptr;
}
