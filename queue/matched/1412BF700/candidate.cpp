// Message constructor: installs the vtable, clears the metadata, runs the descriptor init, points the five string
// fields at the shared empty string and zeroes the scalar fields and the has-bits.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001417F5A38[];   // 0x00000001417F5A38
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_00000001412BF700_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int n18;
    int n1C;
    ProtoString_1413B9650* pA;                  // 0x20
    ProtoString_1413B9650* pB;                  // 0x28
    int n30;
    bool b34;
    ProtoString_1413B9650* pC;                  // 0x38
    ProtoString_1413B9650* pD;                  // 0x40
    ProtoString_1413B9650* pE;                  // 0x48
    int n50;
};

// 0x00000001412BF700
sub_00000001412BF700_Msg* sub_00000001412BF700(sub_00000001412BF700_Msg* m)
{
    m->pVtbl = g_00000001417F5A38;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->pC = pEmpty;
    m->pD = pEmpty;
    m->pE = pEmpty;
    m->n18 = 0;
    m->n1C = 0;
    m->n30 = 0;
    m->b34 = false;
    m->n50 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
