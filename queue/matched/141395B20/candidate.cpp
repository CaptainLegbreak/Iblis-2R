// Constructs a generated message: vtable, empty unknown-fields string, the one-time defaults, then its fields
// cleared and its string set to the shared empty string.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141723B38[];   // 0x0000000141723B38
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_0000000141395B20_String
{
    char* pData;                        // +0x00
    unsigned long long nSize;           // +0x08
    unsigned long long nCapacity;       // +0x10
    char szBuffer[16];                  // +0x18
};

struct sub_0000000141395B20_Message
{
    void** pVtbl;                                  // +0x00
    sub_0000000141395B20_String tUnknown;          // +0x08
    unsigned int aHasBits[1];                      // +0x30
    int nCachedSize;                               // +0x34
    int n38;                                       // +0x38
    int n3C;                                       // +0x3C
    ProtoString_14132B2C0* pName;       // +0x40
};

// 0x0000000141395B20
sub_0000000141395B20_Message* sub_0000000141395B20(sub_0000000141395B20_Message* m)
{
    m->pVtbl = g_0000000141723B38;
    m->tUnknown.pData = m->tUnknown.szBuffer;
    m->tUnknown.nSize = 0;
    m->tUnknown.nCapacity = 0x800000000000000fULL;
    m->tUnknown.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    m->pName = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->n38 = 0;
    m->n3C = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
