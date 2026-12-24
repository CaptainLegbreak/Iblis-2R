extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171A448[];   // 0x000000014171A448
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString14134EBB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413DD530Strc
{
    const void* pVTable;                    // 0x00
    InlineString14134EBB0 Name;             // 0x08
    long long n30;                          // 0x30
    long long n38;                          // 0x38
    long long n40;                          // 0x40
    ProtoString_14132B2C0* p48;             // 0x48
    long long n50;                          // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    int n70;                                // 0x70
    int pad74;                              // 0x74
    long long n78;                          // 0x78
};

// Message constructor: empty inline name, three cleared fields, shared defaults initialised, then its fields cleared and one set to the default string.
// 0x000000014134EBB0
void* sub_000000014134EBB0(D2Message1413DD530Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014171A448;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n60 = 0;
    pObject->n68 = 0;
    pObject->n70 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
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
