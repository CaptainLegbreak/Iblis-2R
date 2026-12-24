extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_000000014171A4A8[];   // 0x000000014171A4A8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct InlineString_141347260
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set while the inline buffer is used
    char aInline[16];                           // 0x18
};

struct sub_0000000141347260_Msg
{
    const void* pVtbl;                          // 0x00
    InlineString_141347260 tName;               // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    void* p38;                                  // 0x38
    ProtoString_14132B2C0* pA;                  // 0x40
    ProtoString_14132B2C0* pB;                  // 0x48
    ProtoString_14132B2C0* pC;                  // 0x50
    int n58;                                    // 0x58
    bool b5C;                                   // 0x5C
    bool b5D;                                   // 0x5D
    void* p60;                                  // 0x60
};

// 0x0000000141347260
sub_0000000141347260_Msg* sub_0000000141347260(sub_0000000141347260_Msg* m)
{
    m->pVtbl = g_000000014171A4A8;
    m->tName.nSize = 0;
    m->tName.pData = m->tName.aInline;
    m->tName.nCapacity = 0x800000000000000full;
    m->tName.aInline[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->pC = pEmpty;
    m->p38 = 0;
    m->n58 = 0;
    m->b5C = false;
    m->b5D = false;
    m->p60 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
