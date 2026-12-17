struct D2InventoryGridStrc
{
    char unknown[0x10];
    unsigned char nWidth;
    char padding[7];
    void** pCells;
};
// 0x0000000140284A50
int sub_0000000140284A50(D2InventoryGridStrc* pGrid, int nX, int nY, unsigned char nWidth, unsigned char nHeight)
{
    const int nBottom = nY + nHeight;
    const __int64 nLeft = nX;
    const __int64 nRight = nX + nWidth;
    for (int y = nY; y < nBottom; ++y)
    {
        void** pRow = pGrid->pCells + y * pGrid->nWidth;
        for (__int64 x = nLeft; x < nRight; ++x)
            if (pRow[x])
                return 0;
    }
    return 1;
}
