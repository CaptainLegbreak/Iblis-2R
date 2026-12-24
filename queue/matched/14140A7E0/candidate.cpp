extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_00000001417FF3B0[];   // 0x00000001417FF3B0

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_14140A7E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14140A7E0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14140A7E0
{
    const void* pVtbl;

    Base_14140A7E0() { pVtbl = g_00000001417FF3B0; }
};

struct Object_14140A7E0 : Base_14140A7E0
{
    String_14140A7E0 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    ProtoString_1413B9650* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    int nUnk50;   // 0x50

    Object_14140A7E0();
};

// 0x000000014140A7E0
Object_14140A7E0::Object_14140A7E0()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk40 = pEmpty;
    pUnk38 = nullptr;
    nUnk50 = 0;
    pUnk48 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
