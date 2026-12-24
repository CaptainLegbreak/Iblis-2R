extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001417CCDF8[];   // 0x00000001417CCDF8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_00000001411976D0_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    void* p20;
    ProtoString_1413B9650* pA;
    ProtoString_1413B9650* pB;
    ProtoString_1413B9650* pC;
    ProtoString_1413B9650* pD;
    void* p48;
    void* p50;
    bool b58;
};

// 0x00000001411976D0
sub_00000001411976D0_Msg* sub_00000001411976D0(sub_00000001411976D0_Msg* m)
{
    m->pVtbl = g_00000001417CCDF8;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->pC = pEmpty;
    m->pD = pEmpty;
    m->b58 = false;
    m->p18 = 0;
    m->p20 = 0;
    m->p48 = 0;
    m->p50 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
