extern const void* const g_0000000141717B20; // 0x0000000141717B20
extern const void* const g_000000014173BDD8; // 0x000000014173BDD8

struct Data_14061F1C0 { void* a; void* b; void* c; };
struct Obj_14061F1C0 { const void* pVtbl; Data_14061F1C0 tData; };

// 0x000000014061F1C0
Obj_14061F1C0* sub_000000014061F1C0(const Obj_14061F1C0* pSrc, Obj_14061F1C0* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717B20;
    pDst->tData = pSrc->tData;
    pDst->pVtbl = &g_000000014173BDD8;
    return pDst;
}
