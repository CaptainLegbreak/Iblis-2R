extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141807530[];   // 0x0000000141807530
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString1413DD530
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413DD530Strc
{
    const void* pVTable;                    // 0x00
    InlineString1413DD530 Name;             // 0x08
    long long n30;                          // 0x30
    long long n38;                          // 0x38
    long long n40;                          // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    long long n50;                          // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    int n70;                                // 0x70
    int pad74;                              // 0x74
    long long n78;                          // 0x78
};

// Message constructor: empty inline name, three cleared fields, shared defaults initialised, then its fields cleared and one set to the default string.
// 0x00000001413DD530
void* sub_00000001413DD530(D2Message1413DD530Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141807530;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n60 = 0;
    pObject->n68 = 0;
    pObject->n70 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->n38 = 0;
    pObject->n40 = 0;
    pObject->p48 = pDefault;
    pObject->n50 = 0;
    pObject->n58 = 0;
    pObject->n78 = 0;
    return pObject;
}
