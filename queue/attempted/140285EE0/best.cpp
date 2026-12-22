struct Unit;
struct Grid
{
    unsigned char reserved[16];
    unsigned char nWidth;                   // 0x10
    unsigned char nHeight;                  // 0x11
    unsigned char reserved12[6];
    Unit** slots;                           // 0x18
};

// How many cells border a w x h block at (x, y) in the grid: each occupied neighbouring cell counts, and a side on
// the grid's edge counts as all occupied. A block with every neighbour taken gives 0xFF.
// 0x0000000140285EE0
int sub_0000000140285EE0(Grid* pGrid, int x, int y, unsigned char w, unsigned char h)
{
    int nCount = 0;
    if (x > 0)
    {
        for (int j = y; j < y + h; ++j)
        {
            if (pGrid->slots[pGrid->nWidth * j + x - 1])
                ++nCount;
        }
    }
    else
        nCount = h;
    int nRight = x + w;
    if (nRight < pGrid->nWidth)
    {
        for (int j = y; j < y + h; ++j)
        {
            if (pGrid->slots[pGrid->nWidth * j + nRight])
                ++nCount;
        }
    }
    else
        nCount += h;
    if (y > 0)
    {
        for (int i = x; i < nRight; ++i)
        {
            if (pGrid->slots[pGrid->nWidth * (y - 1) + i])
                ++nCount;
        }
    }
    else
        nCount += w;
    int nBottom = y + h;
    if (nBottom < pGrid->nHeight)
    {
        for (int i = x; i < nRight; ++i)
        {
            if (pGrid->slots[pGrid->nWidth * nBottom + i])
                ++nCount;
        }
    }
    else
        nCount += w;
    if (nCount >= 2 * (h + w))
        nCount = 0xFF;
    return nCount;
}
