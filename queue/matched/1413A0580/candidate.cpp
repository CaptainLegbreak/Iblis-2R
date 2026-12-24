extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_00000001417247E8[];   // 0x00000001417247E8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct InlineString_1413A0580
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set while the inline buffer is used
    char aInline[16];                           // 0x18
};

struct sub_00000001413A0580_Msg
{
    const void* pVtbl;                          // 0x00
    InlineString_1413A0580 tName;               // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    ProtoString_14132B2C0* pA;                  // 0x38
    ProtoString_14132B2C0* pB;                  // 0x40
    int n48;                                    // 0x48
    bool b4C;                                   // 0x4C
    void* p50;                                  // 0x50
    void* p58;                                  // 0x58
    int n60;                                    // 0x60
};

// 0x00000001413A0580
sub_00000001413A0580_Msg* sub_00000001413A0580(sub_00000001413A0580_Msg* m)
{
    m->pVtbl = g_00000001417247E8;
    m->tName.nSize = 0;
    m->tName.pData = m->tName.aInline;
    m->tName.nCapacity = 0x800000000000000full;
    m->tName.aInline[0] = 0;
    m->p50 = 0;
    m->p58 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->n48 = 0;
    m->b4C = false;
    m->n60 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
