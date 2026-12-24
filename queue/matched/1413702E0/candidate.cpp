extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141711BF0[];   // 0x0000000141711BF0
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString1413702E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413FF0E0Strc
{
    const void* pVTable;
    InlineString1413702E0 Name;
    long long n30;
    ProtoString_14132B2C0* p38;
    long long n40;
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared or set to the default string.
// 0x00000001413702E0
void* sub_00000001413702E0(D2Message1413FF0E0Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_0000000141711BF0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n40 = 0;
    return pObject;
}
