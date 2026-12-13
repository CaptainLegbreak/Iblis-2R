struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CEBA0[];   // 0x00000001417CEBA0
void sub_0000000140713320();   // 0x0000000140713320

struct Msg_00000001411A68D0
{
    void** pVtbl;
    void* pMetadata;                 // 0x08
    unsigned long long nHasBits;     // 0x10
    void* p18;                       // 0x18
    void* p20;                       // 0x20
    ProtoString_1413B9650* pName;    // 0x28
    void* p30;                       // 0x30
    void* p38;                       // 0x38
    int n40;                         // 0x40
    unsigned long long n48;          // 0x48
    void* p50;                       // 0x50
    int n58;                         // 0x58
};

// Message constructor: clears the fields and points the string at the shared empty one.
// 0x00000001411A68D0
Msg_00000001411A68D0* sub_00000001411A68D0(Msg_00000001411A68D0* __restrict m)
{
    m->pVtbl = g_00000001417CEBA0;
    m->pMetadata = 0;
    m->p30 = 0;
    m->p38 = 0;
    m->n40 = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nHasBits = 0;
    m->p18 = 0;
    m->p20 = 0;
    m->pName = pEmpty;
    m->n48 = 1;
    m->n58 = 0;
    return m;
}
