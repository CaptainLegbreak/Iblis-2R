extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_00000001418085E8[];   // 0x00000001418085E8

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_1413E59F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413E59F0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413E59F0
{
    const void* pVtbl;

    Base_1413E59F0() { pVtbl = g_00000001418085E8; }
};

struct Object_1413E59F0 : Base_1413E59F0
{
    String_1413E59F0 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    ProtoString_1413B9650* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    int nUnk48;   // 0x48

    Object_1413E59F0();
};

// 0x00000001413E59F0
Object_1413E59F0::Object_1413E59F0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk38 = pEmpty;
    pUnk40 = nullptr;
    nUnk48 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
