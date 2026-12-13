extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001417D4138[];   // 0x00000001417D4138
void sub_0000000140713320();   // 0x0000000140713320

struct sub_00000001411CA020_Msg
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28
    ProtoString_1413B9650* pString30;   // 0x30
    ProtoString_1413B9650* pString38;   // 0x38
    int n40;                            // 0x40
    bool b44;                           // 0x44
    bool b45;                           // 0x45
    ProtoString_1413B9650* pString48;   // 0x48
    ProtoString_1413B9650* pString50;   // 0x50
    ProtoString_1413B9650* pString58;   // 0x58
    ProtoString_1413B9650* pString60;   // 0x60
    ProtoString_1413B9650* pString68;   // 0x68
};

// Protobuf message constructor: empty strings, zeroed scalars.
// 0x00000001411CA020
void* sub_00000001411CA020(void* pObject)
{
    sub_00000001411CA020_Msg* m = static_cast<sub_00000001411CA020_Msg*>(pObject);
    m->pVtbl = g_00000001417D4138;
    m->pMetadata = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->aHasBits[0] = 0;
    m->nCachedSize = 0;
    m->pString18 = pEmpty;
    m->pString20 = pEmpty;
    m->pString28 = pEmpty;
    m->pString30 = pEmpty;
    m->pString38 = pEmpty;
    m->pString48 = pEmpty;
    m->pString50 = pEmpty;
    m->pString58 = pEmpty;
    m->pString60 = pEmpty;
    m->pString68 = pEmpty;
    m->n40 = 0;
    m->b44 = false;
    m->b45 = false;
    return m;
}
