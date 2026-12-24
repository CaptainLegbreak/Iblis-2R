extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417F0140[];   // 0x00000001417F0140
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Msg
{
    void** pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    ProtoString_1413B9650* pName;
    void* p28;
    void* p30;
    ProtoString_1413B9650* pValue;
    int n40;
};

// 0x0000000141298B90
Msg* sub_0000000141298B90(Msg* m)
{
    m->pVtbl = g_00000001417F0140;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->pName = pEmpty;
    m->pValue = pEmpty;
    m->nCachedSize = 0;
    m->n18 = 0;
    m->n1C = 16;
    m->p28 = 0;
    m->n40 = 0;
    m->p30 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
