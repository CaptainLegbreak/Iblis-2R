struct Rect_1401415D0
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

struct Cell_1401415D0
{
    char pad00[0x08];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    char pad10[0x48 - 0x10];
};

struct CellList_1401415D0
{
    char pad00[0x20];
    Cell_1401415D0* pCells;                 // 0x20
    unsigned int nCount;                    // 0x28
};

struct Room_1401415D0
{
    char pad00[0x08];
    CellList_1401415D0* pCellList;          // 0x08
    char pad10[0x80 - 0x10];
    Rect_1401415D0 tRect;                   // 0x80
};

// Returns the room's cell that holds the point (nX, nY), in cells of 5 units from the room's corner.
// 0x00000001401415D0
Cell_1401415D0* sub_00000001401415D0(Room_1401415D0* pRoom, int nX, int nY)
{
    if (!pRoom)
        return 0;
    Rect_1401415D0 tRect = pRoom->tRect;
    int nCellX = (nX - tRect.nX) / 5;
    int nCellY = (nY - tRect.nY) / 5;
    CellList_1401415D0* pList = pRoom->pCellList;
    if (!pList)
        return 0;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        Cell_1401415D0* pCell = &pList->pCells[i];
        if (pCell->nX == nCellX && pCell->nY == nCellY)
            return pCell;
    }
    return 0;
}
