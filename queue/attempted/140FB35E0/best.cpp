extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* g_00000001417B8AE8[];   // 0x00000001417B8AE8
extern void* g_00000001417B8B08[];   // 0x00000001417B8B08

struct Pair_140FB35E0
{
    void* p;
    int n;
};

struct Range_140FB35E0
{
    void* pFirst;
    void* pSecond;
};

struct Object_140FB35E0
{
    void** volatile pVtbl;                  // 0x000
    int n08;                                // 0x008
    int n0C;                                // 0x00C
    int n10;                                // 0x010
    char pad14[4];
    void** volatile pSecondVtbl;            // 0x018
    void* p20;                              // 0x020
    bool b28;                               // 0x028
    int n2C;                                // 0x02C
    int n30;                                // 0x030
    char pad34[0x50 - 0x34];
    void* p50;                              // 0x050
    int n58;                                // 0x058
    void* p60;                              // 0x060
    void* p68;                              // 0x068
    void* p70;                              // 0x070
    int n78;                                // 0x078
    void* p80;                              // 0x080
    float f88;                              // 0x088
    void* p90;                              // 0x090
    bool b98;                               // 0x098
    void* pA0;                              // 0x0A0
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    void* pB8;                              // 0x0B8
    Pair_140FB35E0 aPairs[9];               // 0x0C0
    void* p150;                             // 0x150
    Range_140FB35E0 tRange;                 // 0x158
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    bool b198;                              // 0x198
};

// 0x0000000140FB35E0
Object_140FB35E0* sub_0000000140FB35E0(Object_140FB35E0* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->n10 = 0;
    pThis->b28 = false;
    pThis->pVtbl = (void**)g_000000014171B3F0;
    pThis->pSecondVtbl = (void**)g_00000001417320E0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->n2C = 1;
    pThis->n30 = 0;
    pThis->p80 = 0;
    pThis->f88 = 1.0f;
    pThis->p90 = 0;
    pThis->b98 = false;
    pThis->pB0 = 0;
    pThis->pB8 = 0;
    for (int i = 0; i < 9; ++i)
    {
        pThis->aPairs[i].p = 0;
        pThis->aPairs[i].n = 0;
    }
    pThis->pVtbl = g_00000001417B8AE8;
    pThis->p150 = 0;
    pThis->pSecondVtbl = g_00000001417B8B08;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->n78 = 0;
    pThis->pA0 = 0;
    pThis->pA8 = 0;
    pThis->p168 = 0;
    Range_140FB35E0 tRange = {};
    pThis->tRange = tRange;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->b198 = false;
    return pThis;
}
