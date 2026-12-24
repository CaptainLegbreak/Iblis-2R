extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10
extern void* g_00000001416C2A20[];   // 0x00000001416C2A20
extern void* g_00000001416C2A18[];   // 0x00000001416C2A18

struct Object_140EC3420
{
    void** volatile pVtbl;          // 0x00
    int n08;                        // 0x08
    volatile int n0C;               // 0x0C
    int n10;                        // 0x10
    void** volatile pSecondVtbl;    // 0x18
    void* p20;                      // 0x20
    bool b28;                       // 0x28
    volatile int n2C;               // 0x2C
    volatile int n30;               // 0x30
    unsigned char pad34[0x50 - 0x34];
    void* p50;                      // 0x50
    volatile int n58;               // 0x58
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    volatile float f78;             // 0x78
    void* p80;                      // 0x80
    bool b88;                       // 0x88
};

// Constructor: runs the two base constructors (each sets its vtable pair), then the derived fields.
// 0x0000000140EC3420
Object_140EC3420* sub_0000000140EC3420(Object_140EC3420* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pSecondVtbl = vt_DerivedSecond_140F396C0;
    pThis->n30 = 0;
    pThis->b28 = false;
    pThis->n2C = 1;
    pThis->pVtbl = g_00000001416C2A20;
    pThis->pSecondVtbl = g_00000001416C2A18;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->f78 = 1.0f;
    pThis->p80 = 0;
    pThis->b88 = false;
    return pThis;
}
