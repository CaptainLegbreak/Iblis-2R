struct Buffer_14077C8A0;
bool sub_00000001407792A0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0

struct Buffer_14077C8A0
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    // Sets the size, growing the storage by half again plus 8 when it is too small.
    bool Resize(unsigned int nNewSize)
    {
        if (nSize == nNewSize)
            return true;
        if (nSize < nNewSize)
        {
            unsigned int nNewCapacity;
            if (nCapacity == 0)
                nNewCapacity = nNewSize;
            else if (nNewSize <= nCapacity)
                goto set;
            else if (nNewSize == 0)
                nNewCapacity = 8;
            else
            {
                nNewCapacity = nNewSize + 8 + nNewSize / 2;
                if (nNewCapacity < nNewSize)
                    return false;
            }
            if (!sub_00000001407792A0(this, nNewCapacity))
                return false;
        }
    set:
        nSize = nNewSize;
        return true;
    }
};

struct Grid_140FC0610
{
    char a00[0x64];
    unsigned int nColumns;              // 0x64
    char a68[8];
    unsigned int nRows;                 // 0x70
    char a74[4];
    Buffer_14077C8A0 tCells;            // 0x78
    Buffer_14077C8A0 tEdges;            // 0x88
};

// Sizes the cell array to rows x columns and the edge array to twice that.
// 0x0000000140FC0610
bool sub_0000000140FC0610(Grid_140FC0610* pGrid)
{
    unsigned int nCells = pGrid->nRows;
    if (nCells)
    {
        nCells *= pGrid->nColumns;
        const unsigned int nEdges = nCells * 2;
        pGrid->tCells.Resize(nCells);
        if (pGrid->tEdges.nSize)
            pGrid->tEdges.Resize(nEdges);
    }
    return true;
}
