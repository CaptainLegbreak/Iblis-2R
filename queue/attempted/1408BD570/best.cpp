// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408DACB0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408DACB0

struct Target_14095A350
{
    char aPad00[0x24];
    unsigned short nFlags;              // 0x24
    char aPad26[0x7C - 0x26];
    int nCount7C;                       // 0x7C
};

struct Scratch_14095A350
{
    void* aData[0x1D0 / 8];
};

void sub_0000000140904220(Target_14095A350* pTarget, Scratch_14095A350* pOut, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140904220

struct Item_1408BD570
{
    void* pArg00;                       // 0x00
    void* pArg08;                       // 0x08
    void* pArg10;                       // 0x10
    void* pArg18;                       // 0x18
    void* pArg20;                       // 0x20
    Target_14095A350* pTarget;          // 0x28
    int nArg30;                         // 0x30
};

struct Pass_1408BD570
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

    void sub_00000001408BD570(const Item_1408BD570* pItem);
};

// Fills a scratch record from the item's target and draws it with the state its flags pick; draws it once more
// with the extra state when the target has a second count.
// 0x00000001408BD570
void Pass_1408BD570::sub_00000001408BD570(const Item_1408BD570* pItem)
{
    Target_14095A350* pTarget = pItem->pTarget;
    void* pArg20 = pItem->pArg20;
    int nArg30 = pItem->nArg30;
    Scratch_14095A350 tScratch;
    sub_0000000140904220(pTarget, &tScratch, pArg00, pItem->pArg18, pItem->pArg10, pItem->pArg08, pItem->pArg00);
    unsigned short nFlags = pTarget->nFlags;
    void* pState;
    if (((unsigned char)nFlags >> 6) & 1)
        pState = pFirst;
    else if (((unsigned char)nFlags >> 5) & 1)
        pState = pSecond;
    else
        pState = pDefault;
    sub_00000001408DACB0(pTarget, pArg08, *ppArg10, nArg30, pArg20, pTarget, &tScratch, pTarget, this->pArg20, pState, 0);
    if (pTarget->nCount7C != 0)
        sub_00000001408DACB0(pTarget, pArg08, *ppArg10, nArg30, pArg20, pTarget, &tScratch, pTarget, this->pArg20, pExtra, 0);
}
