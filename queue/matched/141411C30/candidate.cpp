// A copy constructor: an empty name string, cleared fields, a registration call, the default-string pointer, then merges from the source.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_000000014180C370[];   // 0x000000014180C370
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString141411C30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message141411C30Strc
{
    const void* pVTable;
    InlineString141411C30 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    long long n40;                          // 0x40
    long long n48;                          // 0x48
    int n50;                                // 0x50
};

void MergeFrom(D2Message141411C30Strc* pThis, const D2Message141411C30Strc* pFrom);   // 0x00000001414122B0
// iblis: differs the other unit declares it void() and leaves its arguments out; here it is called with the new object and the source to copy (rcx, rdx)

// 0x0000000141411C30
D2Message141411C30Strc* sub_0000000141411C30(D2Message141411C30Strc* pObject, const D2Message141411C30Strc* pFrom)
{
    pObject->pVTable = (const void*)g_000000014180C370;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n40 = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    _ReadWriteBarrier();
    pObject->n30 = 0;
    pObject->p38 = pDefault;
    MergeFrom(pObject, pFrom);
    return pObject;
}
