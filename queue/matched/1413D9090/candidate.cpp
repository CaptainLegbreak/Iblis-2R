extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

extern void* g_0000000141807170[];   // 0x0000000141807170
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString1413D9090
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message1413D9090
{
    const void* pVTable;                    // 0x00
    InlineString1413D9090 Name;             // 0x08
    int nCachedSize;                        // 0x30
    int aHasBits[5];                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x48
    ProtoString_1413B9650* pSecond;         // 0x50
    ProtoString_1413B9650* pThird;          // 0x58
    ProtoString_1413B9650* pFourth;         // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    bool b80;                               // 0x80
};

// Constructor: an empty name string, the registration call, then four default strings and cleared fields.
// 0x00000001413D9090
Message1413D9090* sub_00000001413D9090(Message1413D9090* pObject)
{
    pObject->pVTable = (const void*)g_0000000141807170;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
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
