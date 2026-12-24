// A message constructor: an empty name string, cleared fields, the empty-string setup call, then the string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141810EB8[];   // 0x0000000141810EB8

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_1414280D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1414280D0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1414280D0
{
    const void* pVtbl;

    Base_1414280D0() { pVtbl = g_0000000141810EB8; }
};

struct Object_1414280D0 : Base_1414280D0
{
    String_1414280D0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    void* pUnk50;                           // 0x50
    void* pUnk58;                           // 0x58
    int nUnk60;                             // 0x60
    int nUnk64;                             // 0x64
    int nUnk68;                             // 0x68

    Object_1414280D0();
};

// 0x00000001414280D0
Object_1414280D0::Object_1414280D0()
    : pUnk50(nullptr), pUnk58(nullptr), nUnk60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
    pThird = pEmpty;
    nUnk68 = 0;
}
