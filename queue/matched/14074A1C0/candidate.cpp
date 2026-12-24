#include <cstring>

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_000000014174FFD8[];   // 0x000000014174FFD8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_000000014074A1C0_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    ProtoString_1413B9650* pA;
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

// 0x000000014074A1C0
sub_000000014074A1C0_Msg* sub_000000014074A1C0(sub_000000014074A1C0_Msg* m)
{
    m->pVtbl = g_000000014174FFD8;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    m->pA = g_0000000141DEAF58;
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
