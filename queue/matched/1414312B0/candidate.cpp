extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141811850[];   // 0x0000000141811850
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString1414312B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1414312B0Strc
{
    const void* pVTable;
    InlineString1414312B0 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    long long n48;
    long long n50;
    int n58;
    int n5C;
    int n60;
};

// Message constructor: empty inline name, repeated field cleared, shared defaults initialised, then the string fields set to the default string.
// 0x00000001414312B0
void* sub_00000001414312B0(D2Message1414312B0Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141811850;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    pObject->n58 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->n60 = 0;
    return pObject;
}
