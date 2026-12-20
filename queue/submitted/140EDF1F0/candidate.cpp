// Ported by tools/clone_port.py from the verified 0x0000000140FBD990 (sub_0000000140FBD990): the same code once relocations are masked.
extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
namespace LinkedVtables { extern void* vt_DerivedSecond_140FBD990[]; }   // 0x00000001417AE598
extern void* g_00000001417AE508[];   // 0x00000001417AE508
// The derived class's second-base vtable is identical to its base's, and the linker folded the two.
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598

struct Object_0000000140FBD990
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
    long volatile n58;              // 0x58, written last as in the original
    char pad5C[0x60 - 0x5C];
    void* p60;                      // 0x60
    void* p68;                      // 0x68
};

// Constructor: the base constructors run in turn, each setting its own vtables, then the members start empty.
// 0x0000000140EDF1F0
Object_0000000140FBD990* Object_140EDF1F0(Object_0000000140FBD990* pThis)
{
    pThis->nRefs = 0;
    pThis->nWeakRefs = 0;
    pThis->pVtbl = (void**)g_000000014171B3F0;
    pThis->pSecondVtbl = (void**)g_00000001417320E0;
    pThis->n10 = 0;
    pThis->p20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = LinkedVtables::vt_DerivedSecond_140FBD990;
    pThis->n30 = 0;
    pThis->b28 = false;
    pThis->n2C = 1;
    pThis->pVtbl = g_00000001417AE508;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->p50 = 0;
    pThis->n58 = -1;
    pThis->p60 = 0;
    pThis->p68 = 0;
    return pThis;
}
