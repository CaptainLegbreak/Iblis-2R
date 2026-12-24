// A message constructor: an empty name string, the defaults registration call, then the default-string pointer in
// six string fields and the other fields cleared.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141734568[];   // 0x0000000141734568
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct InlineString141491930
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message14151FF70Strc
{
    const void* pVTable;
    InlineString141491930 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    ProtoString_14132B2C0* p40;             // 0x40
    long long n48;                          // 0x48
    ProtoString_14132B2C0* p50;             // 0x50
    ProtoString_14132B2C0* p58;             // 0x58
    ProtoString_14132B2C0* p60;             // 0x60
    ProtoString_14132B2C0* p68;             // 0x68
    int n70;                                // 0x70
};

// 0x0000000141491930
void* sub_0000000141491930(D2Message14151FF70Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141734568;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->p50 = pDefault;
    pObject->p58 = pDefault;
    pObject->p60 = pDefault;
    pObject->p68 = pDefault;
    pObject->n48 = 0;
    pObject->n70 = 0;
    return pObject;
}
