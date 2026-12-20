// Copies nRows rows of 32-bit pixels into a buffer nDstWidth wide, cropping each row or padding it with zeros.
// 0x0000000140F7C070
void sub_0000000140F7C070(const unsigned int* pSrc, unsigned int nSrcWidth, unsigned int* pDst, unsigned int nDstWidth, unsigned int nRows)
{
    unsigned int nCopy = nDstWidth < nSrcWidth ? nDstWidth : nSrcWidth;
    for (unsigned int nRow = 0; nRow < nRows; ++nRow)
    {
        unsigned int nX = 0;
        for (; nX < nCopy; ++nX)
            pDst[nX] = pSrc[nX];
        for (; nX < nDstWidth; ++nX)
            pDst[nX] = 0;
        pDst += nDstWidth;
        pSrc += nSrcWidth;
    }
}
