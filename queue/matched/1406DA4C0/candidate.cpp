#include <cstring>

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_0000000141663130[];   // 0x0000000141663130
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_00000001406DA4C0_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    ProtoString_14132B2C0* pA;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    void* p60;
    int n68;
};

// 0x00000001406DA4C0
sub_00000001406DA4C0_Msg* sub_00000001406DA4C0(sub_00000001406DA4C0_Msg* m)
{
    m->pVtbl = g_0000000141663130;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    m->pA = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->n18 = 0;
    m->n1C = 0;
    m->p28 = 0;
    m->p30 = 0;
    m->p38 = 0;
    m->p40 = 0;
    m->p48 = 0;
    m->p50 = 0;
    m->p58 = 0;
    m->p60 = 0;
    m->n68 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
