extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
// The middle class's second-base vtable, folded by the linker with the one 140FBD990 names.
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* g_00000001417B6D80[];   // 0x00000001417B6D80
extern void* g_00000001417B6DA0[];   // 0x00000001417B6DA0

struct Object_0000000140FA0F40
{
    void** volatile pVtbl;          // 0x00; volatile stands in for the compiler-written vptr stores
    long volatile nRefs;            // 0x08
    long volatile nWeakRefs;        // 0x0C
    int n10;                        // 0x10
    char pad14[0x18 - 0x14];
    void** volatile pSecondVtbl;    // 0x18; second base
    void* p20;                      // 0x20
    bool b28;                       // 0x28
    char pad29[0x2C - 0x29];
    long volatile n2C;              // 0x2C
    long volatile n30;              // 0x30
    char pad34[0x50 - 0x34];
    void* p50;                      // 0x50
    long volatile n58;              // 0x58, written in place as in the original
    char pad5C[0x60 - 0x5C];
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    float volatile f70;             // 0x70, written in place as in the original
    char pad74[4];
    void* p78;                      // 0x78
    bool b80;                       // 0x80
    char pad81[0x90 - 0x81];
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pA0;                      // 0xA0
    void* pA8;                      // 0xA8
    void* pB0;                      // 0xB0
    void* pB8;                      // 0xB8
};

// Constructor: the base constructors run in turn, each setting its own vtables, then the members start empty
// (a -1 handle at 0x58 and a scale of 1 at 0x70).
// 0x0000000140FA0F40
Object_0000000140FA0F40* sub_0000000140FA0F40(Object_0000000140FA0F40* pThis)
{
    pThis->nRefs = 0;
    pThis->nWeakRefs = 0;
    pThis->pVtbl = (void**)g_000000014171B3F0;
    pThis->pSecondVtbl = (void**)((char*)g_00000001417320E0);
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->n30 = 0;
    pThis->b28 = false;
    pThis->n2C = 1;
    pThis->pVtbl = g_00000001417B6D80;
    pThis->pSecondVtbl = g_00000001417B6DA0;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->f70 = 1.0f;
    pThis->p78 = 0;
    pThis->b80 = false;
    pThis->p90 = 0;
    pThis->p98 = 0;
    pThis->pA0 = 0;
    pThis->pA8 = 0;
    pThis->pB0 = 0;
    pThis->pB8 = 0;
    return pThis;
}
