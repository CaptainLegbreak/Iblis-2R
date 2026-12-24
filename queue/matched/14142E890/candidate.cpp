extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_0000000141811598[];   // 0x0000000141811598

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_14142E890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14142E890()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14142E890
{
    const void* pVtbl;

    Base_14142E890() { pVtbl = g_0000000141811598; }
};

struct Object_14142E890 : Base_14142E890
{
    String_14142E890 tName;                 // 0x08
    unsigned aHasBits[1];   // 0x30
    int nCachedSize;   // 0x34
    void* pUnk38;   // 0x38
    ProtoString_1413B9650* pUnk40;   // 0x40
    int nUnk48;   // 0x48

    Object_14142E890();
};

// 0x000000014142E890
Object_14142E890::Object_14142E890()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pUnk40 = pEmpty;
    nUnk48 = 0;
    pUnk38 = nullptr;
    memset(aHasBits, 0, sizeof(aHasBits));
}
