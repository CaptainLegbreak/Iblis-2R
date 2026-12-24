// A message constructor: an empty name string, the empty-string setup call, then cleared fields and two string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_00000001418093E8[];   // 0x00000001418093E8

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_1413F0500
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413F0500()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413F0500
{
    const void* pVtbl;

    Base_1413F0500() { pVtbl = g_00000001418093E8; }
};

struct Object_1413F0500 : Base_1413F0500
{
    String_1413F0500 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    ProtoString_1413B9650* pFirst;          // 0x48
    ProtoString_1413B9650* pSecond;         // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    int nUnk68;                             // 0x68

    Object_1413F0500();
};

// 0x00000001413F0500
Object_1413F0500::Object_1413F0500()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
    pUnk40 = nullptr;
    pUnk38 = nullptr;
    nUnk68 = 0;
    pUnk58 = nullptr;
    pUnk60 = nullptr;
}
