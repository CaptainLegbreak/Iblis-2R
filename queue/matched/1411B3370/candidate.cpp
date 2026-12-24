extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CFD20[];   // 0x00000001417CFD20
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_00000001411B3370_Msg
{
    void MergeFrom(const sub_00000001411B3370_Msg& from);   // 0x00000001411B3B30
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* pName;
    void* p20;
    void* p28;
    int n30;
};


// Copy constructor: default fields, then merge from the source message.
// 0x00000001411B3370
sub_00000001411B3370_Msg* sub_00000001411B3370(sub_00000001411B3370_Msg* m, const sub_00000001411B3370_Msg* pFrom)
{
    m->pVtbl = g_00000001417CFD20;
    m->pMetadata = 0;
    m->p20 = 0;
    m->p28 = 0;
    m->n30 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    m->pName = pEmpty;
    m->MergeFrom(*(const sub_00000001411B3370_Msg*)pFrom);
    return m;
}
