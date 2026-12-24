extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171A628[];   // 0x000000014171A628
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString141348100
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message1413D68D0Strc
{
    const void* pVTable;                // 0x00
    InlineString141348100 Name;         // 0x08
    long long n30;                      // 0x30
    ProtoString_14132B2C0* p38;         // 0x38
    ProtoString_14132B2C0* p40;         // 0x40
    long long n48;                      // 0x48
    ProtoString_14132B2C0* p50;         // 0x50
    long long n58;                      // 0x58
    bool b60;                           // 0x60
    bool b61;                           // 0x61
    int n64;                            // 0x64
    ProtoString_14132B2C0* p68;         // 0x68
    long long n70;                      // 0x70
    long long n78;                      // 0x78
    int n80;                            // 0x80
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared or set to the default string.
// 0x0000000141348100
void* sub_0000000141348100(D2Message1413D68D0Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014171A628;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->n48 = 0;
    pObject->p50 = pDefault;
    pObject->b60 = false;
    pObject->b61 = false;
    pObject->n58 = 0;
    pObject->n64 = 0;
    pObject->p68 = pDefault;
    pObject->n80 = 0;
    pObject->n70 = 0;
    pObject->n78 = 0;
    return pObject;
}
