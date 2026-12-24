struct Grid_1402B7300
{
    char unk0x00[0x08];
    int nEnabled;                           // 0x08
    char unk0x0C[0x0C];
    unsigned long long* pCells;             // 0x18
    int* pRowOffsets;                       // 0x20

    unsigned long long Cell(long long nX, long long nY) const
    {
        return pCells[pRowOffsets[nY] + nX];
    }
};

struct Layer_1402B7300
{
    char unk0x00[0x28];
    Grid_1402B7300* aGrids[4];              // 0x28
    Grid_1402B7300* pMain;                  // 0x48
    char unk0x50[0x08];
    int nGrids;                             // 0x58
};

struct Room_1402B7300
{
    char unk0x000[0x200];
    Grid_1402B7300 tAlt;                    // 0x200
    char unk0x228[0x2A0 - 0x228];
    Grid_1402B7300 tMain;                   // 0x2A0
};

struct Rect_1402B7300
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

// Returns whether every marked cell of the room rectangle lands on a free, open cell of the layer at (nX, nY).
// 0x00000001402B7300
bool sub_00000001402B7300(int nX, int nY, Layer_1402B7300* pLayer, const Rect_1402B7300* pRect, Room_1402B7300* pRoom)
{
    for (long long i = 0; i < pRect->nHeight; ++i)
    {
        for (long long j = 0; j < pRect->nWidth; ++j)
        {
            long long nRoomX = pRect->nX + j;
            int nRoomY = pRect->nY + (int)i;
            if ((pRoom->tMain.Cell(nRoomX, nRoomY) & 2) || (pRoom->tAlt.nEnabled && (pRoom->tAlt.Cell(nRoomX, nRoomY) & 1)))
            {
                unsigned long long nCell = pLayer->pMain->Cell(nX + j, nY + i);
                if ((nCell & 0x3F0FF00) || !(nCell & 2))
                    return false;
                for (long long k = 0; k < pLayer->nGrids; ++k)
                {
                    Grid_1402B7300* pGrid = pLayer->aGrids[k];
                    if (pGrid && (pGrid->Cell(nX + j, nY + i) & 1))
                        return false;
                }
            }
        }
    }
    return true;
}
