// A constructor: an empty name string, a registration call, one cleared field and seven string pointers set to the
// shared empty string.
extern const char g_0000000141733BC8[];   // 0x0000000141733BC8

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_141489ED0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141489ED0()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141489ED0
{
    const void* pVtbl;

    Base_141489ED0() { pVtbl = g_0000000141733BC8; }
};

struct Object_141489ED0 : Base_141489ED0
{
    String_141489ED0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14132B2C0* pFields[7];      // 0x38

    Object_141489ED0();
};

// 0x0000000141489ED0
Object_141489ED0::Object_141489ED0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    for (int i = 0; i < 7; ++i)
    {
        pFields[i] = pEmpty;
    }
}
