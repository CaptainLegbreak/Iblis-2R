extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141724208[];   // 0x0000000141724208

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_14139AD00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14139AD00()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14139AD00
{
    const void* pVtbl;

    Base_14139AD00() { pVtbl = g_0000000141724208; }
};

struct Message_14139AD00 : Base_14139AD00
{
    String_14139AD00 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pText;           // 0x38
    void* pFirst;                           // 0x40
    void* pSecond;                          // 0x48
    void* pThird;                           // 0x50
    int nValue;                             // 0x58

    Message_14139AD00();
};

// Message constructor: an empty inline string, the registration call, cleared has-bits and cached size, the string
// field set to the shared default, then the scalar fields zeroed.
// 0x000000014139AD00
Message_14139AD00::Message_14139AD00()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    nCachedSize = 0;
    pText = pDefault;
    nValue = 0;
    pFirst = 0;
    pSecond = 0;
    pThird = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
