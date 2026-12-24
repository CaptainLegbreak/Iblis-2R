// A message constructor: an empty name string, cleared fields, the empty-string setup call, then one string field pointed at the shared empty string and one cleared.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141806380[];   // 0x0000000141806380

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_1413D04C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413D04C0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413D04C0
{
    const void* pVtbl;

    Base_1413D04C0() { pVtbl = g_0000000141806380; }
};

struct Object_1413D04C0 : Base_1413D04C0
{
    String_1413D04C0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48
    ProtoString_1413B9650* pFirst;          // 0x50
    ProtoString_1413B9650* pSecond;         // 0x58

    Object_1413D04C0();
};

// 0x00000001413D04C0
Object_1413D04C0::Object_1413D04C0()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = nullptr;
}
