extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* g_00000001417B3410[];   // 0x00000001417B3410
extern void* g_00000001417B3408[];   // 0x00000001417B3408

struct Object_140F804E0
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
    char pad5C[4];
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    volatile float fScale;                         // 0x88, starts at 1
    char pad8C[4];
    void* p90;                              // 0x90
    bool b98;                               // 0x98
};

// Constructor: runs the two inlined base constructors (each installs its vtables), then sets this class's fields.
// 0x0000000140F804E0
Object_140F804E0* sub_0000000140F804E0(Object_140F804E0* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(const_cast<char*>(g_000000014171B3F0));
    pThis->pSecondVtbl = reinterpret_cast<void**>(const_cast<char*>(g_00000001417320E0));
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->n30 = 0;
    pThis->b28 = false;
    pThis->n2C = 1;
    pThis->pVtbl = g_00000001417B3410;
    pThis->pSecondVtbl = g_00000001417B3408;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->p78 = 0;
    pThis->p80 = 0;
    pThis->fScale = 1.0f;
    pThis->p90 = 0;
    pThis->b98 = false;
    return pThis;
}
