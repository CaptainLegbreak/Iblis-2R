// A message constructor: an empty name string, cleared fields, the empty-string setup call, then two string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141810FB8[];   // 0x0000000141810FB8

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_141428F20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141428F20()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141428F20
{
    const void* pVtbl;

    Base_141428F20() { pVtbl = g_0000000141810FB8; }
};

struct Object_141428F20 : Base_141428F20
{
    String_141428F20 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    void* pUnk48;                           // 0x48
    void* pUnk50;                           // 0x50
    int nUnk58;                             // 0x58

    Object_141428F20();
};

// 0x0000000141428F20
Object_141428F20::Object_141428F20()
    : pUnk48(nullptr), pUnk50(nullptr), nUnk58(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
}
