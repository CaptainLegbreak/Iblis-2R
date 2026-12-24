extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_000000014180BA58[];   // 0x000000014180BA58

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_14140DC50
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14140DC50()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14140DC50
{
    const void* pVtbl;

    Base_14140DC50() { pVtbl = g_000000014180BA58; }
};

struct Object_14140DC50 : Base_14140DC50
{
    String_14140DC50 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    ProtoString_1413B9650* pUnk48;   // 0x48

    Object_14140DC50();
};

// 0x000000014140DC50
Object_14140DC50::Object_14140DC50()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk48 = pEmpty;
    pUnk38 = nullptr;
    pUnk40 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
