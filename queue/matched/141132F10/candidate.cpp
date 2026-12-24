extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416E4408[];   // 0x00000001416E4408
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_0000000141132F10_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    ProtoString_14132B2C0* pA;
    ProtoString_14132B2C0* pB;
    ProtoString_14132B2C0* pC;
    int n40;
    bool b44;
    void* p48;
    ProtoString_14132B2C0* pD;
    ProtoString_14132B2C0* pE;
};

// 0x0000000141132F10
sub_0000000141132F10_Msg* sub_0000000141132F10(sub_0000000141132F10_Msg* m)
{
    m->pVtbl = g_00000001416E4408;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->pC = pEmpty;
    m->pD = pEmpty;
    m->pE = pEmpty;
    m->p18 = 0;
    m->p20 = 0;
    m->n40 = 0;
    m->p48 = 0;
    m->b44 = false;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
