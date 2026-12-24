extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_000000014180CA30[];   // 0x000000014180CA30

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_141417860
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141417860()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141417860
{
    const void* pVtbl;

    Base_141417860() { pVtbl = g_000000014180CA30; }
};

struct Object_141417860 : Base_141417860
{
    String_141417860 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    int nUnk48;   // 0x48
    ProtoString_1413B9650* pUnk50;   // 0x50

    Object_141417860();
};

// 0x0000000141417860
Object_141417860::Object_141417860()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk50 = pEmpty;
    memset(aHasBits, 0, sizeof(aHasBits));
}
