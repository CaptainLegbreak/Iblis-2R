// Message constructor: installs the vtable, clears the metadata, runs the descriptor init, points the five string
// fields at the shared empty string and zeroes the scalar fields and the has-bits.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_0000000141708440[];   // 0x0000000141708440
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_000000014123ABB0_Msg
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int n18;
    int n1C;
    ProtoString_14132B2C0* pA;                  // 0x20
    ProtoString_14132B2C0* pB;                  // 0x28
    int n30;
    bool b34;
    ProtoString_14132B2C0* pC;                  // 0x38
    ProtoString_14132B2C0* pD;                  // 0x40
    ProtoString_14132B2C0* pE;                  // 0x48
    int n50;
};

// 0x000000014123ABB0
sub_000000014123ABB0_Msg* sub_000000014123ABB0(sub_000000014123ABB0_Msg* m)
{
    m->pVtbl = g_0000000141708440;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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
