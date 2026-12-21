extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern char g_00000001417320E0[];   // 0x00000001417320E0
extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern char g_00000001417B0060[];   // 0x00000001417B0060
extern char g_00000001417B0090[];   // 0x00000001417B0090

struct Object_140F47DC0
{
    void** volatile pVtbl;          // 0x00
    int n08;                        // 0x08
    volatile int n0C;               // 0x0C
    int n10;                        // 0x10
    void** volatile pSecondVtbl;    // 0x18
    void* p20;                      // 0x20
    volatile bool b28;              // 0x28
    volatile int n2C;               // 0x2C
    volatile int n30;               // 0x30
    unsigned char pad34[0x50 - 0x34];
    void* p50;                      // 0x50
    volatile int n58;               // 0x58
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    volatile float f70;             // 0x70
    void* p78;                      // 0x78
    bool b80;                       // 0x80
    unsigned char pad81[7];
    volatile int n88;               // 0x88
};

// 0x0000000140F47DC0
Object_140F47DC0* sub_0000000140F47DC0(Object_140F47DC0* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
    pThis->pSecondVtbl = reinterpret_cast<void**>(g_00000001417320E0);
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->b28 = false;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->n2C = 1;
    pThis->n30 = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_00000001417B0090);
    pThis->pSecondVtbl = reinterpret_cast<void**>(g_00000001417B0060);
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->f70 = 1.0f;
    pThis->p78 = 0;
    pThis->b80 = false;
    pThis->n88 = 0;
    return pThis;
}
