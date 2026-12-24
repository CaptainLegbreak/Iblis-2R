extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001417249F8[];   // 0x00000001417249F8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString1413A2480
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1414312B0Strc
{
    const void* pVTable;
    InlineString1413A2480 Name;
    long long n30;
    ProtoString_14132B2C0* p38;
    ProtoString_14132B2C0* p40;
    long long n48;
    long long n50;
    int n58;
    int n5C;
    int n60;
};

// Message constructor: empty inline name, repeated field cleared, shared defaults initialised, then the string fields set to the default string.
// 0x00000001413A2480
void* sub_00000001413A2480(D2Message1414312B0Strc* pObject)
{
    pObject->pVTable = (const void*)g_00000001417249F8;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    pObject->n58 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->n60 = 0;
    return pObject;
}
