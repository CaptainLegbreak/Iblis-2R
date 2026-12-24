// A constructor: an empty name string, a registration call, then two default-string pointers and cleared fields.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141820628[];   // 0x0000000141820628
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString141513260
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message141513260Strc
{
    const void* pVTable;
    InlineString141513260 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    long long n48;                          // 0x48
};

// 0x0000000141513260
void* sub_0000000141513260(D2Message141513260Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_0000000141820628;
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
    pObject->n48 = 0;
    return pObject;
}
