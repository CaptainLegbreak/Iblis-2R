// A message constructor: an empty name string, cleared fields, the empty-string setup call, then one string field pointed at the shared empty string and one cleared.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141734060[];   // 0x0000000141734060

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_14148CB20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14148CB20()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_14148CB20
{
    const void* pVtbl;

    Base_14148CB20() { pVtbl = g_0000000141734060; }
};

struct Object_14148CB20 : Base_14148CB20
{
    String_14148CB20 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14132B2C0* pName;           // 0x38
    void* pUnk40;                           // 0x40
    unsigned long long nUnk48;              // 0x48
    unsigned long long nUnk50;              // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    int nUnk68;                             // 0x68

    Object_14148CB20();
};

// 0x000000014148CB20
Object_14148CB20::Object_14148CB20()
    : pUnk58(nullptr), pUnk60(nullptr), nUnk68(0)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pName = pEmpty;
    pUnk40 = nullptr;
    nUnk50 = 1;
    nUnk48 = 0;
}
