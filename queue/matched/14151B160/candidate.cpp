// A message constructor: an empty name string, cleared fields, the empty-string setup call, then one string field pointed at the shared empty string and one cleared.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141820D00[];   // 0x0000000141820D00

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_14151B160
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14151B160()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14151B160
{
    const void* pVtbl;

    Base_14151B160() { pVtbl = g_0000000141820D00; }
};

struct Object_14151B160 : Base_14151B160
{
    String_14151B160 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_1413B9650* pName;           // 0x38
    void* pUnk40;                           // 0x40
    unsigned long long nUnk48;              // 0x48
    unsigned long long nUnk50;              // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    int nUnk68;                             // 0x68

    Object_14151B160();
};

// 0x000000014151B160
Object_14151B160::Object_14151B160()
    : pUnk58(nullptr), pUnk60(nullptr), nUnk68(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pName = pEmpty;
    pUnk40 = nullptr;
    nUnk50 = 1;
    nUnk48 = 0;
}
