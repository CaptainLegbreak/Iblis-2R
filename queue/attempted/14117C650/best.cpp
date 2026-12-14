extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001417CB438[];   // 0x00000001417CB438
void sub_0000000140713320();   // 0x0000000140713320

struct RepeatedField_14117C650
{
    void* pArena;                    // +0x00
    void* pElements;                 // +0x08
    int nSize;                       // +0x10
};

struct sub_000000014117C650_Msg
{
    const void* pVtbl;
    void* pMetadata;                 // 0x08
    unsigned aHasBits[2];            // 0x10
    RepeatedField_14117C650 tItems;  // 0x18
    ProtoString_1413B9650* pA;       // 0x30
    void* p38;
    ProtoString_1413B9650* pB;       // 0x40
    ProtoString_1413B9650* pC;       // 0x48
    void* p50;
    ProtoString_1413B9650* pD;       // 0x58
    int n60;
    bool b64;
    bool b65;
    bool b66;
    ProtoString_1413B9650* pE;       // 0x68
    ProtoString_1413B9650* pF;       // 0x70
    void* p78;
};

// Message constructor: empty repeated field, every string pointing at the shared empty string, the rest zero.
// 0x000000014117C650
sub_000000014117C650_Msg* sub_000000014117C650(sub_000000014117C650_Msg* m)
{
    m->pVtbl = g_00000001417CB438;
    m->pMetadata = 0;
    m->tItems.pArena = 0;
    m->tItems.pElements = 0;
    m->tItems.nSize = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->aHasBits[0] = 0;
    m->aHasBits[1] = 0;
    m->pA = pEmpty;
    m->p38 = 0;
    m->pB = pEmpty;
    m->pC = pEmpty;
    m->p50 = 0;
    m->pD = pEmpty;
    m->pE = pEmpty;
    m->pF = pEmpty;
    m->b64 = false;
    m->b65 = false;
    m->n60 = 0;
    m->b66 = false;
    m->p78 = 0;
    return m;
}
