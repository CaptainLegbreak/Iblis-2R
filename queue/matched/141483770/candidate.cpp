// A message constructor: unknown-field text, cleared fields, a registration call, then eight empty strings.
extern const char g_0000000141733D48[];   // 0x0000000141733D48

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_141483770
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141483770()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141483770
{
    const void* pVtbl;

    Base_141483770() { pVtbl = g_0000000141733D48; }
};

struct Object_141483770 : Base_141483770
{
    String_141483770 tName;                 // 0x08
    unsigned long long nHasBits;            // 0x30
    ProtoString_14132B2C0* apStrings[8];    // 0x38
    void* pUnk78;                           // 0x78
    void* pUnk80;                           // 0x80
    int nUnk88;                             // 0x88

    Object_141483770();
};

// 0x0000000141483770
Object_141483770::Object_141483770()
    : pUnk78(nullptr), pUnk80(nullptr), nUnk88(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nHasBits = 0;
    for (int i = 0; i < 8; ++i)
        apStrings[i] = pEmpty;
}
