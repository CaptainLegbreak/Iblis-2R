extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417E9A20[];   // 0x00000001417E9A20
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Msg_141267130
{
    void** pVtbl;                       // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pFirst;      // 0x18
    ProtoString_1413B9650* pSecond;     // 0x20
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
// 0x0000000141267130
Msg_141267130* sub_0000000141267130(Msg_141267130* m)
{
    m->pVtbl = g_00000001417E9A20;
    m->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
