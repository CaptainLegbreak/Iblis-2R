struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417F1560[];   // 0x00000001417F1560
void sub_0000000140713320();   // 0x0000000140713320

struct Ring
{
    void* p0;
    Ring* pNext;
    Ring* pPrev;
    bool b18;
    void* p20;
};

struct Msg
{
    void** pVtbl;
    Ring ring;
    void* p30;
    void* p38;
    ProtoString_1413B9650* pName;
    void* p48;
};

// 0x00000001412A5850
Msg* sub_00000001412A5850(Msg* m)
{
    m->pVtbl = g_00000001417F1560;
    Ring* r = &m->ring;
    r->p0 = 0;
    r->pNext = r;
    r->pPrev = r;
    r->b18 = false;
    r->p20 = 0;
    m->p30 = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->pName = pEmpty;
    m->p38 = 0;
    m->p48 = 0;
    return m;
}
