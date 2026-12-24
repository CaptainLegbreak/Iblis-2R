struct Item_140E73C60
{
    char unk0x00[0x10];
    unsigned int nCount;                // 0x10
};

struct Format_140E73C60
{
    char unk0x00[0xC];
    int nStrideA;                       // 0x0C
    int nStrideB;                       // 0x10
};

struct Set_0000000140E64EE0;
void sub_0000000140E73D00(Set_0000000140E64EE0* pSet, void* pArg);   // 0x0000000140E73D00

struct Batch_140E73C60
{
    char unk0x00[0x60];
    unsigned int nItems;                // 0x60
    char unk0x64[0x14];
    char aRange[0x8];                   // 0x78
    Format_140E73C60* pFormat;          // 0x80
    Item_140E73C60* pCurrent;           // 0x88
    int nTotal;                         // 0x90
    int nTotalA;                        // 0x94
    int nTotalB;                        // 0x98
    char unk0x9C[0x4];
    char* pOwner;                       // 0xA0
};

// Walks the batch's items (stored after the header at the next 8-byte boundary past +0x64), makes each one current,
// hands it to the owner and adds its count and its scaled counts to the running totals.
// 0x0000000140E73C60
bool sub_0000000140E73C60(Batch_140E73C60* pBatch)
{
    for (unsigned int i = 0; i < pBatch->nItems; ++i)
    {
        Item_140E73C60** ppItems = (Item_140E73C60**)(((unsigned long long)pBatch + 0x64 + 7) & ~7ull);
        Item_140E73C60* pItem = ppItems[i];
        unsigned int nCount = pItem->nCount;
        pBatch->pCurrent = pItem;
        sub_0000000140E73D00((Set_0000000140E64EE0*)(pBatch->pOwner + 0x18), pBatch->aRange);
        pBatch->nTotal += nCount;
        pBatch->nTotalA += nCount * pBatch->pFormat->nStrideA;
        pBatch->nTotalB += nCount * pBatch->pFormat->nStrideB;
    }
    return true;
}
