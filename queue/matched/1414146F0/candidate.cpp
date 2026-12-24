extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_000000014180C748[];   // 0x000000014180C748
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct InlineString_1414146F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: pData is the local buffer
    char pBuffer[0x10];
};

struct Message_1414146F0
{
    const void* pVTable;                // 0x00
    InlineString_1414146F0 Name;        // 0x08
    long long n30;                      // 0x30
    ProtoString_1413B9650* p38;         // 0x38
    long long n40;                      // 0x40
    long long n48;                      // 0x48
    long long n50;                      // 0x50
    int n58;                            // 0x58
    int n5C;                            // 0x5C
    long long n60;                      // 0x60
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared, set to 1 or to the default string.
// 0x00000001414146F0
Message_1414146F0* sub_00000001414146F0(Message_1414146F0* pObject)
{
    pObject->pVTable = (const void*)g_000000014180C748;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n40 = 1;
    pObject->n58 = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    pObject->n60 = 0;
    pObject->n5C = 1;
    return pObject;
}
