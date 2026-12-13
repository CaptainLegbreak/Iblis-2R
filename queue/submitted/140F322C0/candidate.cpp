struct Grid_0000000140F322C0
{
    char pad00[0x0C];
    unsigned short nVertsPerRow;            // 0x0C
};

// Writes two triangles (i, i+1, i+2, i+2, i+1, i+3) for each quad of four vertices, as 16-bit indices.
// 0x0000000140F322C0
void sub_0000000140F322C0(const Grid_0000000140F322C0* pGrid, unsigned short* pIndices, unsigned short nRows, unsigned short nFirst)
{
    unsigned short nEnd = nRows * pGrid->nVertsPerRow + nFirst;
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
