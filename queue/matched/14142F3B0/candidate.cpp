extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001418116A8[];   // 0x00000001418116A8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct InlineString_14142F3B0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set while the inline buffer is used
    char aInline[16];                           // 0x18
};

struct sub_000000014142F3B0_Msg
{
    const void* pVtbl;                          // 0x00
    InlineString_14142F3B0 tName;               // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    ProtoString_1413B9650* pA;                  // 0x38
    ProtoString_1413B9650* pB;                  // 0x40
    int n48;                                    // 0x48
    bool b4C;                                   // 0x4C
    void* p50;                                  // 0x50
    void* p58;                                  // 0x58
    int n60;                                    // 0x60
};

// 0x000000014142F3B0
sub_000000014142F3B0_Msg* sub_000000014142F3B0(sub_000000014142F3B0_Msg* m)
{
    m->pVtbl = g_00000001418116A8;
    m->tName.nSize = 0;
    m->tName.pData = m->tName.aInline;
    m->tName.nCapacity = 0x800000000000000full;
    m->tName.aInline[0] = 0;
    m->p50 = 0;
    m->p58 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->n48 = 0;
    m->b4C = false;
    m->n60 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
