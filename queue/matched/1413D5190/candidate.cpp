// Constructs a generated message: vtable, empty unknown-fields string, the one-time defaults, then its fields
// cleared and its string set to the shared empty string.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141806ED0[];   // 0x0000000141806ED0
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_00000001413D5190_String
{
    char* pData;                        // +0x00
    unsigned long long nSize;           // +0x08
    unsigned long long nCapacity;       // +0x10
    char szBuffer[16];                  // +0x18
};

struct sub_00000001413D5190_Message
{
    void** pVtbl;                                  // +0x00
    sub_00000001413D5190_String tUnknown;          // +0x08
    unsigned int aHasBits[1];                      // +0x30
    int nCachedSize;                               // +0x34
    int n38;                                       // +0x38
    int n3C;                                       // +0x3C
    ProtoString_1413B9650* pName;       // +0x40
};

// 0x00000001413D5190
sub_00000001413D5190_Message* sub_00000001413D5190(sub_00000001413D5190_Message* m)
{
    m->pVtbl = g_0000000141806ED0;
    m->tUnknown.pData = m->tUnknown.szBuffer;
    m->tUnknown.nSize = 0;
    m->tUnknown.nCapacity = 0x800000000000000fULL;
    m->tUnknown.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    m->pName = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->n38 = 0;
    m->n3C = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
