// A message constructor: an empty name string, the empty-string setup call, then four string fields pointed at the shared empty string and three cleared fields.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const char g_0000000141724C78[];   // 0x0000000141724C78

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1413A4430
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413A4430()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413A4430
{
    const void* pVtbl;

    Base_1413A4430() { pVtbl = g_0000000141724C78; }
};

struct Object_1413A4430 : Base_1413A4430
{
    String_1413A4430 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    ProtoString_14132B2C0* pThird;          // 0x48
    ProtoString_14132B2C0* pFourth;         // 0x50
    int nUnk58;                             // 0x58
    bool bUnk5C;                            // 0x5C
    void* pUnk60;                           // 0x60

    Object_1413A4430();
};

// 0x00000001413A4430
Object_1413A4430::Object_1413A4430()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pUnk30 = nullptr;
    _ReadWriteBarrier();
    pFirst = pEmpty;
    pSecond = pEmpty;
    pThird = pEmpty;
    pFourth = pEmpty;
    nUnk58 = 0;
    bUnk5C = false;
    pUnk60 = nullptr;
}
