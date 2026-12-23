extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* g_00000001417B6D30[];   // 0x00000001417B6D30

namespace Final_140FA08A0
{
// The derived class's second-base vtable is identical to its base's, and the linker folded the two.
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
}

struct Object_140FA08A0
{
    void** volatile pVtbl;          // 0x00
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
    long volatile n58;              // 0x58
    char pad5C[0x60 - 0x5C];
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    char pad70[0x78 - 0x70];
    void* p78;                      // 0x78
    float volatile fScale;          // 0x80
    char pad84[0x88 - 0x84];
    void* p88;                      // 0x88
    bool b90;                       // 0x90
    char pad91[0x98 - 0x91];
    int n98;                        // 0x98
};

// Constructor: the base constructors run in turn, each setting its own vtables, then the members start empty.
// 0x0000000140FA08A0
Object_140FA08A0* sub_0000000140FA08A0(Object_140FA08A0* pThis)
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
    pThis->pVtbl = g_00000001417B6D30;
    pThis->pSecondVtbl = Final_140FA08A0::vt_DerivedSecond_140FBD990;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p78 = 0;
    pThis->fScale = 1.0f;
    pThis->p88 = 0;
    pThis->b90 = false;
    pThis->n98 = 0;
    return pThis;
}
