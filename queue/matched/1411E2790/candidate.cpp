extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416FC390[];   // 0x00000001416FC390
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Msg_1411E2790
{
    void** pVtbl;                       // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_14132B2C0* pFirst;      // 0x18
    ProtoString_14132B2C0* pSecond;     // 0x20
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    float f34;                          // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    int n40;                            // 0x40
    int n44;                            // 0x44
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    int n50;                            // 0x50
    int n54;                            // 0x54
    int n58;                            // 0x58
};

// Protobuf-style message constructor: vtable, no metadata, descriptor defaults initialised, both strings set to the
// shared empty string, then the scalar fields set to their defaults (1 at +0x28, 1.0f at +0x34, the rest 0).
// 0x00000001411E2790
Msg_1411E2790* sub_00000001411E2790(Msg_1411E2790* m)
{
    m->pVtbl = g_00000001416FC390;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->pFirst = pEmpty;
    m->pSecond = pEmpty;
    m->n28 = 1;
    m->n2C = 0;
    m->n30 = 0;
    m->f34 = 1.0f;
    m->n38 = 0;
    m->n3C = 0;
    m->n40 = 0;
    m->n44 = 0;
    m->n48 = 0;
    m->n4C = 0;
    m->n50 = 0;
    m->n54 = 0;
    m->n58 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
