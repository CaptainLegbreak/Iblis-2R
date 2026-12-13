extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* vt_DerivedSecond_140FBD990_Folded[];   // 0x00000001417AE598
// iblis: differs this class's own second-base vtable, identical to 0x1417AE598 and folded into it by the linker
extern void* g_00000001417AEA20[];   // 0x00000001417AEA20

struct Object_140EEC950
{
    void** volatile pVtbl;                  // 0x00
    volatile long n08;                      // 0x08, atomic counter (kept as its own store)
    volatile long n0C;                      // 0x0C, atomic counter
    int n10;                                // 0x10
    char pad14[4];
    void** volatile pSecondVtbl;            // 0x18
    void* p20;                              // 0x20
    bool b28;                               // 0x28
    volatile long n2C;                      // 0x2C, atomic, starts at 1
    int n30;                                // 0x30
    char pad34[0x50 - 0x34];
    void* p50;                              // 0x50
    volatile long n58;                      // 0x58, atomic, starts at -1
    char pad5C[0x60 - 0x5C];
    void* p60;                              // 0x60
    void* p68;                              // 0x68
};

// Constructor: runs the two inlined base constructors (each installs its vtables), then installs this class's vtable
// (the second-base vtable stays the same) and sets its fields.
// 0x0000000140EEC950
Object_140EEC950* sub_0000000140EEC950(Object_140EEC950* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
    pThis->pSecondVtbl = reinterpret_cast<void**>(g_00000001417320E0);
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->n30 = 0;
    pThis->b28 = false;
    pThis->n2C = 1;
    pThis->pVtbl = g_00000001417AEA20;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990_Folded;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    return pThis;
}
