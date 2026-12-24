// Reads one 4 by 4 block of 32-bit texels at a position in an image; at the right and bottom edges the last column
// and the last row that exist are repeated.
struct Size_141055750
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
};
// The same pair seen as a small vector, for the maths done on each component in turn.
struct Vector_141055750
{
    unsigned int a[2];
};

// 0x0000000141055750
void sub_0000000141055750(const unsigned int* pSource, const Size_141055750* pSize, const Size_141055750* pAt, unsigned int* pBlock)
{
    const unsigned int nWidth = pSize->nWidth - pAt->nWidth;
    const unsigned int nHeight = pSize->nHeight - pAt->nHeight;
    if (nWidth >= 4 && nHeight >= 4)
    {
        unsigned int n = 0;
        for (int y = 0; y < 4; ++y)
        {
            pBlock[n++] = pSource[0];
            pBlock[n++] = pSource[1];
            pBlock[n++] = pSource[2];
            pBlock[n++] = pSource[3];
            pSource += pSize->nWidth;
        }
        return;
    }
    Vector_141055750 tLeft;
    tLeft.a[0] = nWidth;
    tLeft.a[1] = nHeight;
    Vector_141055750 tMin;
    for (int i = 0; i < 2; ++i)
        tMin.a[i] = tLeft.a[i] <= 4 ? tLeft.a[i] : 4;
    const Size_141055750 tPart = reinterpret_cast<const Size_141055750&>(tMin);
    unsigned int y = 0;
    for (; y < tPart.nHeight; ++y)
    {
        unsigned int x = 0;
        for (; x < tPart.nWidth; ++x)
            pBlock[y * 4 + x] = pSource[y * pSize->nWidth + x];
        for (unsigned int x2 = x; x2 < 4; ++x2)
            pBlock[y * 4 + x2] = pSource[y * pSize->nWidth + x - 1];
    }
    for (unsigned int y2 = y; y2 < 4; ++y2)
    {
        unsigned int x = 0;
        for (; x < tPart.nWidth; ++x)
            pBlock[y2 * 4 + x] = pSource[(y - 1) * pSize->nWidth + x];
        for (unsigned int x2 = x; x2 < 4; ++x2)
            pBlock[y2 * 4 + x2] = pSource[(y - 1) * pSize->nWidth + x - 1];
    }
}
