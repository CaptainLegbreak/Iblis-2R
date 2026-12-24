// A message constructor: unknown-field text, cleared fields, a registration call, then eight empty strings.
extern const char g_0000000141820928[];   // 0x0000000141820928

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141511DB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141511DB0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141511DB0
{
    const void* pVtbl;

    Base_141511DB0() { pVtbl = g_0000000141820928; }
};

struct Object_141511DB0 : Base_141511DB0
{
    String_141511DB0 tName;                 // 0x08
    unsigned long long nHasBits;            // 0x30
    ProtoString_1413B9650* apStrings[8];    // 0x38
    void* pUnk78;                           // 0x78
    void* pUnk80;                           // 0x80
    int nUnk88;                             // 0x88

    Object_141511DB0();
};

// 0x0000000141511DB0
Object_141511DB0::Object_141511DB0()
    : pUnk78(nullptr), pUnk80(nullptr), nUnk88(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nHasBits = 0;
    for (int i = 0; i < 8; ++i)
        apStrings[i] = pEmpty;
}
