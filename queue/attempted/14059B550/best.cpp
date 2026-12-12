extern const void* const g_0000000141717B20; // 0x0000000141717B20
extern const void* const g_0000000141739758; // 0x0000000141739758

struct Data_14059B550 { void* a; void* b; void* c; void* d; };
struct Obj_14059B550 { const void* pVtbl; Data_14059B550 tData; };

// 0x000000014059B550
Obj_14059B550* sub_000000014059B550(const Obj_14059B550* pSrc, Obj_14059B550* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717B20;
    pDst->tData = pSrc->tData;
    pDst->pVtbl = &g_0000000141739758;
    return pDst;
}
