extern char g_000000014162FB10[];   // 0x000000014162FB10
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern void* g_00000001416C0FA8[];   // 0x00000001416C0FA8

// This class's own second vtable is a separate symbol that the linker folded into 0x1416C0F58
// (the original loads its address again), so it is declared in the class's own scope.
namespace Final_140E5F320
{
    extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
}

struct Object_140E5F320
{
    void** volatile pVtbl;                  // 0x00
    volatile long n08;                      // 0x08
    volatile long n0C;                      // 0x0C
    int n10;                                // 0x10
    char pad14[4];
    void** volatile pSecondVtbl;            // 0x18
    void* p20;                              // 0x20
    bool b28;                               // 0x28
    volatile long n2C;                      // 0x2C, starts at 1
    int n30;                                // 0x30
    char pad34[0x50 - 0x34];
    void* p50;                              // 0x50
    volatile long n58;                      // 0x58, starts at -1
    char pad5C[4];
    int n60;                                // 0x60
    char pad64[0x78 - 0x64];
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    void* p90;                              // 0x90
    int n98;                                // 0x98
    char pad9C[4];
    void* pA0;                              // 0xA0
};

// 0x0000000140E5F320
Object_140E5F320* sub_0000000140E5F320(Object_140E5F320* pThis)
{
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->b28 = false;
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pSecondVtbl = vt_DerivedSecond_140F396C0;
    pThis->n2C = 1;
    pThis->n30 = 0;
    pThis->pVtbl = g_00000001416C0FA8;
    pThis->pSecondVtbl = Final_140E5F320::vt_DerivedSecond_140F396C0;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->n60 = 0;
    pThis->p78 = 0;
    pThis->p80 = 0;
    pThis->p88 = 0;
    pThis->p90 = 0;
    pThis->n98 = 0;
    pThis->pA0 = 0;
    return pThis;
}
