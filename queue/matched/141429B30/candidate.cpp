extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001418110C8[];   // 0x00000001418110C8

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_141429B30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141429B30()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141429B30
{
    const void* pVtbl;

    Base_141429B30() { pVtbl = g_00000001418110C8; }
};

struct Message_141429B30 : Base_141429B30
{
    String_141429B30 tName;                 // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pText;           // 0x38
    void* pFirst;                           // 0x40
    void* pSecond;                          // 0x48
    void* pThird;                           // 0x50
    int nValue;                             // 0x58

    Message_141429B30();
};

// Message constructor: an empty inline string, the registration call, cleared has-bits and cached size, the string
// field set to the shared default, then the scalar fields zeroed.
// 0x0000000141429B30
Message_141429B30::Message_141429B30()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    nCachedSize = 0;
    pText = pDefault;
    nValue = 0;
    pFirst = 0;
    pSecond = 0;
    pThird = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
