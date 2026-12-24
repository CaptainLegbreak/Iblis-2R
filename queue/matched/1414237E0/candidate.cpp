// A message constructor: an empty name string, cleared fields, the empty-string setup call, then the string fields pointed at the shared empty string.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_00000001418107D0[];   // 0x00000001418107D0

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_1414237E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1414237E0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1414237E0
{
    const void* pVtbl;

    Base_1414237E0() { pVtbl = g_00000001418107D0; }
};

struct Object_1414237E0 : Base_1414237E0
{
    String_1414237E0 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pFirst;          // 0x38
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    int nUnk50;                             // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    int nUnk68;                             // 0x68

    Object_1414237E0();
};

// 0x00000001414237E0
Object_1414237E0::Object_1414237E0()
    : pUnk40(nullptr), pUnk48(nullptr), nUnk50(0), pUnk58(nullptr), pUnk60(nullptr), nUnk68(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
}
