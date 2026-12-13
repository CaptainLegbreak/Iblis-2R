struct Grid_140F32260
{
    char pad00[0x0C];
    unsigned int nVertsPerRow;              // 0x0C
};

// Writes two triangles (i, i+1, i+2, i+2, i+1, i+3) for each quad of four vertices.
// 0x0000000140F32260
void sub_0000000140F32260(const Grid_140F32260* pGrid, unsigned int* pIndices, unsigned int nRows, unsigned int nFirst)
{
    unsigned int nEnd = nRows * pGrid->nVertsPerRow + nFirst;
    for (unsigned int i = nFirst; i < nEnd; i += 4)
    {
        pIndices[0] = i;
        pIndices[1] = i + 1;
        pIndices[2] = i + 2;
        pIndices[3] = i + 2;
        pIndices[4] = i + 1;
        pIndices[5] = i + 3;
        pIndices += 6;
    }
}
