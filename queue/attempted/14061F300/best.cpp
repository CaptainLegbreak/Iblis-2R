extern const void* const g_0000000141717B20; // 0x0000000141717B20
extern const void* const g_000000014173BDA0; // 0x000000014173BDA0

struct Data_14061F300 { void* a; void* b; void* c; };
struct Obj_14061F300 { const void* pVtbl; Data_14061F300 tData; };

// 0x000000014061F300
Obj_14061F300* sub_000000014061F300(const Obj_14061F300* pSrc, Obj_14061F300* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717B20;
    pDst->tData = pSrc->tData;
    pDst->pVtbl = &g_000000014173BDA0;
    return pDst;
}
