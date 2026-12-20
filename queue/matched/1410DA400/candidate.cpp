// Packs a 4x4 block's alpha into four 16-bit rows of 4-bit values (BC2 explicit alpha): pixel j of row i goes to
// bits 4j..4j+3 of pOut[i], from the top four bits of its alpha.
struct Pixel_1410DA400
{
    unsigned char r, g, b, a;
};

// 0x00000001410DA400
void sub_00000001410DA400(const Pixel_1410DA400* pPixels, unsigned short* pOut)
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
