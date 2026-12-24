extern const unsigned int g_00000001415E6FB0[6];   // 0x00000001415E6FB0

struct IndexWriter_140E98030
{
    void Fill(unsigned short* pIndices, unsigned int nCount, unsigned short nBase);
};

// Writes nCount groups of twelve 16-bit indices from the fixed pattern, two at a time as 32-bit pairs, each group six
// vertices past the one before, starting at nBase.
// 0x0000000140E98030
void IndexWriter_140E98030::Fill(unsigned short* pIndices, unsigned int nCount, unsigned short nBase)
{
    unsigned short* pEnd = pIndices + nCount * 12;
    unsigned int nPair = nBase | ((unsigned int)nBase << 16);
    if ((unsigned int*)pIndices >= (unsigned int*)pEnd)
        return;
    unsigned int n5 = g_00000001415E6FB0[5] + nPair;
    unsigned int n2 = g_00000001415E6FB0[2] + nPair;
    unsigned int n4 = g_00000001415E6FB0[4] + nPair;
    unsigned int n3 = g_00000001415E6FB0[3] + nPair;
    unsigned int n1 = g_00000001415E6FB0[1] + nPair;
    unsigned int n0 = nPair + g_00000001415E6FB0[0];
    for (unsigned int* pOut = (unsigned int*)pIndices; pOut < (unsigned int*)pEnd; pOut += 6)
    {
        pOut[0] = n0;
        n0 += 0x60006;
        pOut[1] = n1;
        n1 += 0x60006;
        pOut[2] = n2;
        n2 += 0x60006;
        pOut[3] = n3;
        n3 += 0x60006;
        pOut[4] = n4;
        n4 += 0x60006;
        pOut[5] = n5;
        n5 += 0x60006;
    }
}
