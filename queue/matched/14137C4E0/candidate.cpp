// A constructor: an empty name string, a registration call, then the default-string pointer and cleared fields.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_000000014171EC50[];   // 0x000000014171EC50
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct InlineString14137C4E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message14140B300Strc
{
    const void* pVTable;
    InlineString14137C4E0 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    long long n40;                          // 0x40
    bool b48;                               // 0x48
};

// 0x000000014137C4E0
void* sub_000000014137C4E0(D2Message14140B300Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_000000014171EC50;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->b48 = false;
    pObject->n40 = 0;
    return pObject;
}
