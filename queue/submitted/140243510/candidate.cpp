struct Cell_140243820
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Grid_140243820
{
    unsigned char nWidth;                   // 0x00
    unsigned char nHeight;                  // 0x01
};
struct Column_140243820
{
    unsigned char bTaken[16];               // 0x00
};

// How well an item of nWidth by nHeight cells lies at a cell of a grid: the taken cells and walls around it, or -1 when it does not fit.
// 0x0000000140243510
int sub_0000000140243510(Cell_140243820 tCell, unsigned int nWidth, unsigned int nHeight, const Grid_140243820* pGrid, const Column_140243820* pColumns)
{
    if (!nWidth || !nHeight)
        return -1;
    if (tCell.nX >= pGrid->nWidth || tCell.nY >= pGrid->nHeight)
        return -1;
    if (static_cast<unsigned int>(pGrid->nWidth - tCell.nX) < nWidth || static_cast<unsigned int>(pGrid->nHeight - tCell.nY) < nHeight)
        return -1;
    for (unsigned int x = 0; x < nWidth; ++x)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
        {
            if (pColumns[tCell.nX + x].bTaken[tCell.nY + y])
                return -1;
        }
    }
    int nScore = 0;
    if (tCell.nX)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
            nScore += pColumns[tCell.nX - 1].bTaken[tCell.nY + y];
    }
    else
    {
        nScore += nHeight;
    }
    if (pGrid->nWidth - tCell.nX != nWidth)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
            nScore += pColumns[tCell.nX + nWidth].bTaken[tCell.nY + y];
    }
    else
    {
        nScore += nHeight;
    }
    if (tCell.nY)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            nScore += pColumns[tCell.nX + x].bTaken[tCell.nY - 1];
    }
    else
    {
        nScore += nWidth;
    }
    if (pGrid->nHeight - tCell.nY != nHeight)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            nScore += pColumns[tCell.nX + x].bTaken[tCell.nY + nHeight];
    }
    else
    {
        nScore += nWidth;
    }
    return nScore;
}
