extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_000000014171CDB8[];   // 0x000000014171CDB8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString141367510
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413F62F0Strc
{
    const void* pVTable;
    InlineString141367510 Name;   // 0x08
    long long n30;                // 0x30
    long long n38;                // 0x38
    long long n40;                // 0x40
    int n48;                      // 0x48
    int n4C;
    ProtoString_14132B2C0* p50;   // 0x50
    int n58;                      // 0x58
};

// Message constructor: empty inline name, cleared fields, shared defaults initialised, then the default string.
// 0x0000000141367510
void* sub_0000000141367510(D2Message1413F62F0Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014171CDB8;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.nSize = 0;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n38 = 0;
    pObject->n40 = 0;
    pObject->n48 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p50 = pDefault;
    pObject->n58 = 0;
    return pObject;
}
