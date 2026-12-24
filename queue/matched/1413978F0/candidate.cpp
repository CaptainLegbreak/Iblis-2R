extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141713DA8[];   // 0x141713DA8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString1413978F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message141426720Strc
{
    const void* pVTable;
    InlineString1413978F0 Name;
    long long n30;
    ProtoString_14132B2C0* p38;
    ProtoString_14132B2C0* n40;
};

// 0x1413978F0
void* sub_000000014141426720(D2Message141426720Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_0000000141713DA8;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n40 = pDefault;
    return pObject;
}
