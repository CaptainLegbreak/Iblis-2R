extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416E2438[];   // 0x00000001416E2438
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_000000014112ECB0_Msg
{
    void MergeFrom(const sub_000000014112ECB0_Msg& from);   // 0x000000014112F470
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    ProtoString_14132B2C0* pName;
    void* p20;
    void* p28;
    int n30;
};


// Copy constructor: default fields, then merge from the source message.
// 0x000000014112ECB0
sub_000000014112ECB0_Msg* sub_000000014112ECB0(sub_000000014112ECB0_Msg* m, const sub_000000014112ECB0_Msg* pFrom)
{
    m->pVtbl = g_00000001416E2438;
    m->pMetadata = 0;
    m->p20 = 0;
    m->p28 = 0;
    m->n30 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    m->pName = pEmpty;
    m->MergeFrom(*(const sub_000000014112ECB0_Msg*)pFrom);
    return m;
}
