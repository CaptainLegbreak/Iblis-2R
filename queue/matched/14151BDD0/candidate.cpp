extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141820D60[];   // 0x141820D60
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString14151BDD0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message14151BDD0Strc
{
    const void* pVTable;
    InlineString14151BDD0 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* n40;
};

// 0x14151BDD0
void* sub_00000001414151BDD0(D2Message14151BDD0Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_0000000141820D60;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n40 = pDefault;
    return pObject;
}
