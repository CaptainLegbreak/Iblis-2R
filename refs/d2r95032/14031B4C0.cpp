struct Block_14031B4C0
{
    unsigned char aData[0x50];
};

struct Record_14031B4C0
{
    int n00;    // 0x00
    int n04;    // 0x04
    int n08;    // 0x08
    int n0C;    // 0x0C
    int n10;    // 0x10
    int n14;    // 0x14
    int n18;    // 0x18
    int n1C;    // 0x1C
    int n20;    // 0x20
    int n24;    // 0x24
    int n28;    // 0x28
    int n2C;    // 0x2C
    Block_14031B4C0 tBlock;         // 0x30
    bool bHasBlock;                 // 0x80
};

// Copies the twelve values, then the block only when the source has one.
// 0x000000014031B4C0
Record_14031B4C0* sub_000000014031B4C0(Record_14031B4C0* pDest, const Record_14031B4C0* pSrc)
{
    pDest->n00 = pSrc->n00;
    pDest->n04 = pSrc->n04;
    pDest->n08 = pSrc->n08;
    pDest->n0C = pSrc->n0C;
    pDest->n10 = pSrc->n10;
    pDest->n14 = pSrc->n14;
    pDest->n18 = pSrc->n18;
    pDest->n1C = pSrc->n1C;
    pDest->n20 = pSrc->n20;
    pDest->n24 = pSrc->n24;
    pDest->n28 = pSrc->n28;
    pDest->n2C = pSrc->n2C;
    pDest->bHasBlock = pSrc->bHasBlock;
    if (pDest->bHasBlock)
        pDest->tBlock = pSrc->tBlock;
    return pDest;
}
