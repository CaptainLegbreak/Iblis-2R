extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

extern void* g_000000014171A028[];   // 0x000000014171A028
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct InlineString14134A710
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message1413D9090
{
    const void* pVTable;                    // 0x00
    InlineString14134A710 Name;             // 0x08
    int nCachedSize;                        // 0x30
    int aHasBits[5];                        // 0x34
    ProtoString_14132B2C0* pFirst;          // 0x48
    ProtoString_14132B2C0* pSecond;         // 0x50
    ProtoString_14132B2C0* pThird;          // 0x58
    ProtoString_14132B2C0* pFourth;         // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    bool b80;                               // 0x80
};

// Constructor: an empty name string, the registration call, then four default strings and cleared fields.
// 0x000000014134A710
Message1413D9090* sub_000000014134A710(Message1413D9090* pObject)
{
    pObject->pVTable = (const void*)g_000000014171A028;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->pFirst = pDefault;
    pObject->pSecond = pDefault;
    pObject->pThird = pDefault;
    pObject->pFourth = pDefault;
    *(long long*)&pObject->aHasBits[0] = 0;
    *(long long*)&pObject->aHasBits[2] = 0;
    pObject->aHasBits[4] = 0;
    pObject->p70 = 0;
    pObject->p68 = 0;
    pObject->p78 = 0;
    pObject->b80 = false;
    memset(&pObject->nCachedSize, 0, sizeof(pObject->nCachedSize));
    return pObject;
}
