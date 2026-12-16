struct D2UnitStrc;

struct D2InventoryGridStrc
{
    unsigned char _unk0x00[0x10];
    unsigned char nGridWidth;           // 0x10
    unsigned char nGridHeight;          // 0x11
    unsigned char _unk0x12[0x06];
    D2UnitStrc** ppItems;               // 0x18
};

int sub_0000000140284A50(D2InventoryGridStrc* pInventoryGrid, int nX, int nY, unsigned char nItemWidth, unsigned char nItemHeight);   // 0x0000000140284A50

// 0x0000000140286350
int sub_0000000140286350(D2InventoryGridStrc* pInventoryGrid, int* pFreeX, int* pFreeY, unsigned char nItemWidth, unsigned char nItemHeight)
{
    // non-original: explicit hoisted loads replicate LICM across static callee 0x140284A50
    int nGridWidth = pInventoryGrid->nGridWidth;
    int nX = 0;
    if (nGridWidth <= 0)
        return 0;

    int nGridHeight = pInventoryGrid->nGridHeight;
    for (; nX < nGridWidth; ++nX)
    {
        int nY = 0;
        if (nGridHeight > 0)
        {
            D2UnitStrc** ppItems = pInventoryGrid->ppItems;
            for (; nY < nGridHeight; ++nY)
            {
                if (!ppItems[nX + nY * nGridWidth] && nX + nItemWidth <= nGridWidth && nY + nItemHeight <= nGridHeight && sub_0000000140284A50(pInventoryGrid, nX, nY, nItemWidth, nItemHeight))
                {
                    *pFreeX = nX;
                    *pFreeY = nY;
                    return 1;
                }
            }
        }
    }

    return 0;
}
