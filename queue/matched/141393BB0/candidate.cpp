extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141723970[];   // 0x0000000141723970
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct InlineString141393BB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Repeated1414229D0
{
    void* pData;            // +0x00
    void* p08;              // +0x08
    int n10;                // +0x10
};

struct D2Message1414229D0Strc
{
    const void* pVTable;                // 0x00
    InlineString141393BB0 Name;         // 0x08
    int nCachedSize;                    // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    ProtoString_14132B2C0* p40;         // 0x40
    ProtoString_14132B2C0* p48;         // 0x48
    Repeated1414229D0 tFirst;           // 0x50
    Repeated1414229D0 tSecond;          // 0x68
    bool b80;                           // 0x80
};

// Message constructor: empty inline name, two empty repeated fields, shared defaults initialised, then its strings
// set to the default and its scalar fields cleared.
// 0x0000000141393BB0
void* sub_0000000141393BB0(D2Message1414229D0Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141723970;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->tFirst.pData = nullptr;
    pObject->tFirst.p08 = nullptr;
    pObject->tFirst.n10 = 0;
    pObject->tSecond.pData = nullptr;
    pObject->tSecond.p08 = nullptr;
    pObject->tSecond.n10 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    pObject->n34 = 0;
    pObject->n38 = 0;
    pObject->n3C = 0;
    pObject->b80 = false;
    memset(&pObject->nCachedSize, 0, sizeof(pObject->nCachedSize));
    return pObject;
}
