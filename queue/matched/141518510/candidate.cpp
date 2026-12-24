// A constructor: an empty name string, a registration call, one cleared field and seven string pointers set to the
// shared empty string.
extern const char g_0000000141820688[];   // 0x0000000141820688

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141518510
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141518510()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141518510
{
    const void* pVtbl;

    Base_141518510() { pVtbl = g_0000000141820688; }
};

struct Object_141518510 : Base_141518510
{
    String_141518510 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pFields[7];      // 0x38

    Object_141518510();
};

// 0x0000000141518510
Object_141518510::Object_141518510()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    for (int i = 0; i < 7; ++i)
    {
        pFields[i] = pEmpty;
    }
}
