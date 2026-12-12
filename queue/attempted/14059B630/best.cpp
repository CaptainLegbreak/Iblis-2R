extern const void* const g_0000000141717B20; // 0x0000000141717B20
extern const void* const g_00000001417396A0; // 0x00000001417396A0

struct Data_14059B630 { void* a; void* b; void* c; };
struct Obj_14059B630 { const void* pVtbl; Data_14059B630 tData; };

// 0x000000014059B630
Obj_14059B630* sub_000000014059B630(const Obj_14059B630* pSrc, Obj_14059B630* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717B20;
    pDst->tData = pSrc->tData;
    pDst->pVtbl = &g_00000001417396A0;
    return pDst;
}
