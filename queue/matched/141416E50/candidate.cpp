// A protobuf-style message constructor: an empty name string, cleared fields, a registration call, then the
// default-string pointers.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141802038[];   // 0x0000000141802038
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString141416E50
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_141416E50
{
    const void* pVTable;
    InlineString141416E50 Name;   // 0x08
    long long n30;   // 0x30
    ProtoString_1413B9650* p38;   // 0x38
    long long n40;   // 0x40
    long long n48;   // 0x48
    int n50;   // 0x50
    int unk0x54;
    long long n58;   // 0x58
    long long n60;   // 0x60
    int n68;   // 0x68
    int unk0x6C;
    ProtoString_1413B9650* p70;   // 0x70
};

// 0x0000000141416E50
void* sub_0000000141416E50(Message_141416E50* pObject)
{
    pObject->pVTable = (const void*)g_0000000141802038;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.nSize = 0;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n40 = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    pObject->n58 = 0;
    pObject->n60 = 0;
    pObject->n68 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p70 = pDefault;
    return pObject;
}
