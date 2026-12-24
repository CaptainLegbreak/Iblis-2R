extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141723F00[];   // 0x0000000141723F00
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct InlineString141398400
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message141427230Strc
{
    const void* pVTable;
    InlineString141398400 Name;   // 0x08
    long long n30;                // 0x30
    ProtoString_14132B2C0* p38;   // 0x38
    long long n40;                // 0x40
    long long n48;                // 0x48
    int n50;                      // 0x50
    int n54;
    int n58;                      // 0x58
};

// Message constructor: empty inline name, cleared fields, shared defaults initialised, then the default string.
// 0x0000000141398400
void* sub_0000000141398400(D2Message141427230Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141723F00;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.nSize = 0;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n40 = 0;
    pObject->n48 = 0;
    pObject->n50 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n58 = 0;
    return pObject;
}
