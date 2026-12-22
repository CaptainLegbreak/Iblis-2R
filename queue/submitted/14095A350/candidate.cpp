// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408DACB0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408DACB0

struct Target_14095A350
{
    char aPad00[0x78];
    int nCount78;                       // 0x78
    int nCount7C;                       // 0x7C
};

struct Scratch_14095A350
{
    void* aData[0x1D0 / 8];
};

void sub_0000000140904220(Target_14095A350* pTarget, Scratch_14095A350* pOut, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140904220

struct Item_14095A350
{
    void* pArg00;                       // 0x00
    void* pArg08;                       // 0x08
    void* pArg10;                       // 0x10
    void* pArg18;                       // 0x18
    int* pId;                           // 0x20
    Target_14095A350* pTarget;          // 0x28
    void* pArg30;                       // 0x30
    int nArg38;                         // 0x38
};

struct Visitor_14095A350
{
    int* pId;                           // 0x00
    void** ppArg08;                     // 0x08
    void* pArg10;                       // 0x10
    void** ppArg18;                     // 0x18
    void* pUnknown20;                   // 0x20
    void* pArg28;                       // 0x28
    char* pBase30;                      // 0x30
    bool* pFound;                       // 0x38
};

// For an item whose id matches, fills a scratch record from its target and passes it on; flags when the target has counts.
// 0x000000014095A350
void sub_000000014095A350(Visitor_14095A350* pThis, const Item_14095A350* pItem)
{
    int* pId = pItem->pId;
    void* pArg30 = pItem->pArg30;
    int nArg38 = pItem->nArg38;
    if (*pId != *pThis->pId)
        return;
    Target_14095A350* pTarget = pItem->pTarget;
    Scratch_14095A350 tScratch;
    sub_0000000140904220(pTarget, &tScratch, *pThis->ppArg08, pItem->pArg18, pItem->pArg10, pItem->pArg08, pItem->pArg00);
    sub_00000001408DACB0(pTarget, pThis->pArg10, *pThis->ppArg18, nArg38, pArg30, pTarget, &tScratch, pTarget, pThis->pArg28, pThis->pBase30 + 0x1030, 0);
    if (pTarget->nCount78 != 0 || pTarget->nCount7C != 0)
        *pThis->pFound = true;
}
