struct Color_141057790
{
    unsigned char b;    // 0x00
    unsigned char g;    // 0x01
    unsigned char r;    // 0x02
    unsigned char a;    // 0x03

    Color_141057790();   // 0x00000001402DCFB0
    // iblis: differs the shared do-nothing constructor, seen here as this colour's default constructor

    Color_141057790(unsigned char nB, unsigned char nG, unsigned char nR, unsigned char nA)
    {
        b = nB;
        g = nG;
        r = nR;
        a = nA;
    }
};

extern const unsigned char g_0000000141D203D0[256];   // 0x0000000141D203D0  5-bit channel to 8 bits
extern const unsigned char g_0000000141D201D0[256];   // 0x0000000141D201D0  6-bit channel to 8 bits

struct Block_141057790
{
    unsigned short nColor0;     // 0x00
    unsigned short nColor1;     // 0x02
    unsigned int nIndices;      // 0x04
};

// Decodes one 4x4 BC1 (DXT1) block into 16 BGRA colours, four to a row.
// 0x0000000141057790
void sub_0000000141057790(const Block_141057790* pBlock, Color_141057790* pOut)
{
    Color_141057790 aColors[4];
    unsigned int nColor0 = pBlock->nColor0;
    unsigned int nColor1 = pBlock->nColor1;
    unsigned int nB0 = g_0000000141D203D0[(unsigned char)nColor0];
    unsigned int nB1 = g_0000000141D203D0[(unsigned char)nColor1];
    nColor0 >>= 5;
    nColor1 >>= 5;
    aColors[0].b = (unsigned char)nB0;
    aColors[0].a = 0xFF;
    aColors[1].b = (unsigned char)nB1;
    aColors[1].a = 0xFF;
    unsigned int nG0 = g_0000000141D201D0[(unsigned char)nColor0];
    unsigned int nG1 = g_0000000141D201D0[(unsigned char)nColor1];
    aColors[0].g = (unsigned char)nG0;
    aColors[1].g = (unsigned char)nG1;
    nColor0 >>= 6;
    nColor1 >>= 6;
    unsigned int nR0 = g_0000000141D203D0[nColor0];
    unsigned int nR1 = g_0000000141D203D0[nColor1];
    aColors[0].r = (unsigned char)nR0;
    aColors[1].r = (unsigned char)nR1;
    unsigned int nSumB = nB0 + nB1;
    unsigned int nSumG = nG1 + nG0;
    unsigned int nSumR = nR0 + nR1;
    if (pBlock->nColor0 > pBlock->nColor1)
    {
        aColors[3].a = 0xFF;
        aColors[2].b = (unsigned char)((nB0 + (nSumB + 1)) / 3);
        aColors[3].b = (unsigned char)((nB1 + (nSumB + 1)) / 3);
        aColors[2].g = (unsigned char)((nG0 + (nSumG + 1)) / 3);
        aColors[3].g = (unsigned char)((nG1 + (nSumG + 1)) / 3);
        aColors[2].r = (unsigned char)((nR0 + (nSumR + 1)) / 3);
        aColors[3].r = (unsigned char)((nR1 + (nSumR + 1)) / 3);
    }
    else
    {
        aColors[2].b = (unsigned char)(nSumB / 2);
        aColors[2].g = (unsigned char)(nSumG / 2);
        aColors[2].r = (unsigned char)(nSumR / 2);
        aColors[3] = Color_141057790(0, 0, 0, 0);
    }
    aColors[2].a = 0xFF;

    unsigned int nIndices = pBlock->nIndices;
    for (int nRow = 0; nRow < 4; ++nRow)
    {
        unsigned char nBits = (unsigned char)nIndices;
        nIndices >>= 8;
        for (int nColumn = 0; nColumn < 4; ++nColumn)
            pOut[nRow * 4 + nColumn] = aColors[(nBits >> (nColumn * 2)) & 3];
    }
}
