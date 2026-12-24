extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171A328[];   // 0x000000014171A328
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString14134D330
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413DBCB0Strc
{
    const void* pVTable;                    // 0x00
    InlineString14134D330 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    ProtoString_14132B2C0* p40;             // 0x40
    long long n48;                          // 0x48
    ProtoString_14132B2C0* p50;             // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    int n70;                                // 0x70
    int pad74;                              // 0x74
    int n78;                                // 0x78
};

// Message constructor: empty inline name, three cleared fields, shared defaults initialised, then its fields cleared or set to the default string.
// 0x000000014134D330
void* sub_000000014134D330(D2Message1413DBCB0Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014171A328;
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
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->n48 = 0;
    pObject->p50 = pDefault;
    pObject->n58 = 0;
    pObject->n78 = 0;
    return pObject;
}
