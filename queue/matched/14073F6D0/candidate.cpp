extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_000000014174E9F0[];   // 0x000000014174E9F0
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_000000014073F6D0_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* p18;
    ProtoString_1413B9650* p20;
    void* p28;
    ProtoString_1413B9650* p30;
    void* p38;
    void* p40;
    ProtoString_1413B9650* p48;
    void* p50;
};

// 0x000000014073F6D0
sub_000000014073F6D0_Msg* sub_000000014073F6D0(sub_000000014073F6D0_Msg* m)
{
    m->pVtbl = g_000000014174E9F0;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->p18 = pEmpty;
    m->p20 = pEmpty;
    m->p30 = pEmpty;
    m->p48 = pEmpty;
    m->p28 = 0;
    m->p38 = 0;
    m->p40 = 0;
    m->p50 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
