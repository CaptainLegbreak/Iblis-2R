// Packs a 4x4 block's alpha into four 16-bit rows of 4-bit values (BC2 explicit alpha): pixel j of row i goes to
// bits 4j..4j+3 of pOut[i], from the top four bits of its alpha.
struct Pixel_141056130
{
    unsigned char r, g, b, a;
};

// 0x0000000141056130
void sub_0000000141056130(const Pixel_141056130* pPixels, unsigned short* pOut)
{
    for (unsigned int nRow = 0; nRow < 4; ++nRow)
    {
        pOut[nRow] = 0;
        unsigned short nScale = 1;
        for (unsigned int nColumn = 0; nColumn < 4; ++nColumn)
        {
            pOut[nRow] += (unsigned short)((pPixels[nRow * 4 + nColumn].a >> 4) * nScale);
            nScale <<= 4;
        }
    }
}
