// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408697B0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408697B0

struct Target_1408E7620
{
    char aPad00[0x24];
    unsigned short nFlags;              // 0x24
    char aPad26[0x7C - 0x26];
    int nCount7C;                       // 0x7C
};

struct Scratch_1408E7620
{
    void* aData[0x1D0 / 8];
};

void sub_0000000140892C80(Target_1408E7620* pTarget, Scratch_1408E7620* pOut, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140892C80

struct Item_14084C070
{
    void* pArg00;                       // 0x00
    void* pArg08;                       // 0x08
    void* pArg10;                       // 0x10
    void* pArg18;                       // 0x18
    void* pArg20;                       // 0x20
    Target_1408E7620* pTarget;          // 0x28
    int nArg30;                         // 0x30
};

struct Pass_14084C070
{
    void* pArg00;                       // 0x00
    void* pArg08;                       // 0x08
    void** ppArg10;                     // 0x10
    char pad18[8];
    void* pArg20;                       // 0x20
    void* pFirst;                       // 0x28
    void* pSecond;                      // 0x30
    void* pDefault;                     // 0x38
    void* pExtra;                       // 0x40

    void sub_000000014084C070(const Item_14084C070* pItem);
};

// Fills a scratch record from the item's target and draws it with the state its flags pick; draws it once more
// with the extra state when the target has a second count.
// 0x000000014084C070
void Pass_14084C070::sub_000000014084C070(const Item_14084C070* pItem)
{
    Target_1408E7620* pTarget = pItem->pTarget;
    void* pArg20 = pItem->pArg20;
    int nArg30 = pItem->nArg30;
    Scratch_1408E7620 tScratch;
    sub_0000000140892C80(pTarget, &tScratch, pArg00, pItem->pArg18, pItem->pArg10, pItem->pArg08, pItem->pArg00);
    unsigned short nFlags = pTarget->nFlags;
    void* pState;
    if (((unsigned char)nFlags >> 6) & 1)
        pState = pFirst;
    else if (((unsigned char)nFlags >> 5) & 1)
        pState = pSecond;
    else
        pState = pDefault;
    sub_00000001408697B0(pTarget, pArg08, *ppArg10, nArg30, pArg20, pTarget, &tScratch, pTarget, this->pArg20, pState, 0);
    if (pTarget->nCount7C != 0)
        sub_00000001408697B0(pTarget, pArg08, *ppArg10, nArg30, pArg20, pTarget, &tScratch, pTarget, this->pArg20, pExtra, 0);
}
