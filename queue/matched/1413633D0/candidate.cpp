extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171C738[];   // 0x000000014171C738
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct InlineString_1413633D0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;   // top bit: pData is the local buffer
    char pBuffer[0x10];
};

struct Message_1413633D0
{
    const void* pVTable;                // 0x00
    InlineString_1413633D0 Name;        // 0x08
    long long n30;                      // 0x30
    long long n38;                      // 0x38
    ProtoString_14132B2C0* p40;         // 0x40
    ProtoString_14132B2C0* p48;         // 0x48
    long long n50;                      // 0x50
    int n58;                            // 0x58
    short n5C;                          // 0x5C
    char n5E;                           // 0x5E
    ProtoString_14132B2C0* p60;         // 0x60
    int n68;                            // 0x68
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared or set to the default string.
// 0x00000001413633D0
Message_1413633D0* sub_00000001413633D0(Message_1413633D0* pObject)
{
    pObject->pVTable = (const void*)g_000000014171C738;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    pObject->p60 = pDefault;
    pObject->n38 = 0;
    pObject->n50 = 0;
    pObject->n5C = 0;
    pObject->n58 = 0;
    pObject->n68 = 0;
    pObject->n5E = 0;
    return pObject;
}
