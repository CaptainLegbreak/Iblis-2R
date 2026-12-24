extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_0000000141807410[];   // 0x0000000141807410
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct InlineString_1413D5A30
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set while the inline buffer is used
    char aInline[16];                           // 0x18
};

struct sub_00000001413D5A30_Msg
{
    const void* pVtbl;                          // 0x00
    InlineString_1413D5A30 tName;               // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    void* p38;                                  // 0x38
    ProtoString_1413B9650* pA;                  // 0x40
    ProtoString_1413B9650* pB;                  // 0x48
    ProtoString_1413B9650* pC;                  // 0x50
    int n58;                                    // 0x58
    bool b5C;                                   // 0x5C
    bool b5D;                                   // 0x5D
    void* p60;                                  // 0x60
};

// 0x00000001413D5A30
sub_00000001413D5A30_Msg* sub_00000001413D5A30(sub_00000001413D5A30_Msg* m)
{
    m->pVtbl = g_0000000141807410;
    m->tName.nSize = 0;
    m->tName.pData = m->tName.aInline;
    m->tName.nCapacity = 0x800000000000000full;
    m->tName.aInline[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
