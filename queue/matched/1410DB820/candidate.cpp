extern const unsigned char g_0000000141E0F200[];   // 0x0000000141E0F200
extern const unsigned char g_0000000141E0F600[];   // 0x0000000141E0F600

struct Block_1410DB820
{
    unsigned short nColor0;                 // 0x00
    unsigned short nColor1;                 // 0x02
    unsigned int nIndices;                  // 0x04
};

inline unsigned int Remap_1410DB820(unsigned int nColor, const unsigned char* pTable)
{
    const unsigned char nRed = pTable[g_0000000141E0F200[nColor >> 11]];
    const unsigned char nGreen = pTable[g_0000000141E0F600[(unsigned char)((nColor >> 5) & 63)]];
    const unsigned char nBlue = pTable[g_0000000141E0F200[(unsigned char)(nColor & 31)]];
    return ((nRed & 0xF8) << 8) | ((nGreen & 0xFC) << 3) | (nBlue >> 3);
}

// Runs a BC1 block's two end colours through a byte table and keeps the block's mode, reordering the end colours and
// the indices where the new ones compare differently.
// 0x00000001410DB820
void sub_00000001410DB820(const Block_1410DB820* pFrom, Block_1410DB820* pTo, const unsigned char* pTable)
{
    const unsigned int nWord = *(const unsigned int*)pFrom; const unsigned int nOld0 = (unsigned short)nWord;
    const unsigned int nOld1 = nWord >> 16;
    const unsigned int nNew0 = Remap_1410DB820(nOld0, pTable);
    const unsigned int nNew1 = Remap_1410DB820(nOld1, pTable);
    const int bOld = nOld0 > nOld1; const int bNew = nNew0 > nNew1;
    if (bNew == bOld)
    {
        *(unsigned int*)pTo = nNew1 << 16 | nNew0;
        pTo->nIndices = pFrom->nIndices;
    }
    else if (bOld & (nNew0 == nNew1))
    {
        *(unsigned int*)pTo = nNew1 << 16 | nNew0;
        const unsigned int nIndices = pFrom->nIndices;
        pTo->nIndices = ((nIndices >> 1) & 0x55555555) + (nIndices & 0x55555555);
    }
    else
    {
        *(unsigned int*)pTo = nNew0 << 16 | nNew1;
        pTo->nIndices = ~pFrom->nIndices;
    }
}
