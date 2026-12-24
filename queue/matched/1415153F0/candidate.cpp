extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001418208C8[];   // 0x00000001418208C8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString1415153F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1415153F0Strc
{
    const void* pVTable;
    InlineString1415153F0 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared or set to the default string.
// 0x00000001415153F0
void* sub_00000001415153F0(D2Message1415153F0Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_00000001418208C8;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    return pObject;
}
