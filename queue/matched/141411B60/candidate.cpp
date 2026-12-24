extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_000000014180C370[];   // 0x000000014180C370

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_141411B60
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141411B60()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141411B60
{
    const void* pVtbl;

    Base_141411B60() { pVtbl = (const char*)g_000000014180C370; }
};

struct Object_141411B60 : Base_141411B60
{
    String_141411B60 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    ProtoString_1413B9650* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    int nUnk50;   // 0x50

    Object_141411B60();
};

// 0x0000000141411B60
Object_141411B60::Object_141411B60()
    : pUnk40(nullptr), pUnk48(nullptr), nUnk50(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk38 = pEmpty;
    memset(aHasBits, 0, sizeof(aHasBits));
}
