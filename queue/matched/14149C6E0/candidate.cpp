extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141734D28[];   // 0x0000000141734D28
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs returns ProtoString pointer, discarded here
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct InlineString14149C6E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message14152AD20Strc
{
    const void* pVTable;
    InlineString14149C6E0 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    ProtoString_14132B2C0* p40;             // 0x40
    ProtoString_14132B2C0* p48;             // 0x48
    ProtoString_14132B2C0* p50;             // 0x50
    long long n58;                          // 0x58
    ProtoString_14132B2C0* p60;             // 0x60
    long long n68;                          // 0x68
    long long n70;                          // 0x70
};

// 0x000000014149C6E0
void* sub_000000014149C6E0(D2Message14152AD20Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141734D28;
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
    pObject->p48 = pDefault;
    pObject->p50 = pDefault;
    pObject->p60 = pDefault;
    pObject->n58 = 0;
    pObject->n68 = 0;
    pObject->n70 = 0;
    return pObject;
}
