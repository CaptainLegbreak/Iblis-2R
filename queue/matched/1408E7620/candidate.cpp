// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408697B0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408697B0

struct Target_1408E7620
{
    char aPad00[0x78];
    int nCount78;                       // 0x78
    int nCount7C;                       // 0x7C
};

struct Scratch_1408E7620
{
    void* aData[0x1D0 / 8];
};

void sub_0000000140892C80(Target_1408E7620* pTarget, Scratch_1408E7620* pOut, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140892C80

struct Item_1408E7620
{
    void* pArg00;                       // 0x00
    void* pArg08;                       // 0x08
    void* pArg10;                       // 0x10
    void* pArg18;                       // 0x18
    int* pId;                           // 0x20
    Target_1408E7620* pTarget;          // 0x28
    void* pArg30;                       // 0x30
    int nArg38;                         // 0x38
};

struct Visitor_1408E7620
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
// 0x00000001408E7620
void sub_00000001408E7620(Visitor_1408E7620* pThis, const Item_1408E7620* pItem)
{
    int* pId = pItem->pId;
    void* pArg30 = pItem->pArg30;
    int nArg38 = pItem->nArg38;
    if (*pId != *pThis->pId)
        return;
    Target_1408E7620* pTarget = pItem->pTarget;
    Scratch_1408E7620 tScratch;
    sub_0000000140892C80(pTarget, &tScratch, *pThis->ppArg08, pItem->pArg18, pItem->pArg10, pItem->pArg08, pItem->pArg00);
    sub_00000001408697B0(pTarget, pThis->pArg10, *pThis->ppArg18, nArg38, pArg30, pTarget, &tScratch, pTarget, pThis->pArg28, pThis->pBase30 + 0x1030, 0);
    if (pTarget->nCount78 != 0 || pTarget->nCount7C != 0)
        *pThis->pFound = true;
}
