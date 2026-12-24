extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_0000000141809BE8[];   // 0x0000000141809BE8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString1413F62F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413F62F0Strc
{
    const void* pVTable;
    InlineString1413F62F0 Name;   // 0x08
    long long n30;                // 0x30
    long long n38;                // 0x38
    long long n40;                // 0x40
    int n48;                      // 0x48
    int n4C;
    ProtoString_1413B9650* p50;   // 0x50
    int n58;                      // 0x58
};

// Message constructor: empty inline name, cleared fields, shared defaults initialised, then the default string.
// 0x00000001413F62F0
void* sub_00000001413F62F0(D2Message1413F62F0Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141809BE8;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.nSize = 0;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n38 = 0;
    pObject->n40 = 0;
    pObject->n48 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p50 = pDefault;
    pObject->n58 = 0;
    return pObject;
}
