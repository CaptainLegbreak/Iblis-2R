extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141702B10[];   // 0x0000000141702B10
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Msg
{
    void** pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    int n18;
    int n1C;
    ProtoString_14132B2C0* pName;
    void* p28;
    void* p30;
    ProtoString_14132B2C0* pValue;
    int n40;
};

// 0x0000000141214040
Msg* sub_0000000141214040(Msg* m)
{
    m->pVtbl = g_0000000141702B10;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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
