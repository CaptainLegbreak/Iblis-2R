extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417CFD20[];   // 0x00000001417CFD20
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct Message_00000001411B3B30
{
    void MergeFrom(const Message_00000001411B3B30& from);   // 0x00000001411B3B30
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
Message_00000001411B3B30* sub_00000001411B3370(Message_00000001411B3B30* m, const Message_00000001411B3B30* pFrom)
{
    m->pVtbl = g_00000001417CFD20;
    m->pMetadata = 0;
    m->p20 = 0;
    m->p28 = 0;
    m->n30 = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    m->pName = pEmpty;
    m->MergeFrom(*(const Message_00000001411B3B30*)pFrom);
    return m;
}
