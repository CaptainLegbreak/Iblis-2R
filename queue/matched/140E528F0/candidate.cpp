// Widens an 8-bit image to 32 bits per pixel, flipping it vertically: the last source row goes to the first
// destination row. Strides are in bytes.

// 0x0000000140E528F0
void sub_0000000140E528F0(const unsigned char* pSrc, unsigned int nSrcStride, unsigned int* pDst, unsigned int nDstStride,
    unsigned int nWidth, unsigned int nHeight)
{
    const unsigned char* pSrcRow = pSrc + (nHeight - 1) * nSrcStride;
    unsigned int* pDstRow = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pDst) + (nHeight - 1) * nDstStride);
    for (unsigned int y = 0; y < nHeight; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            pDstRow[x] = pSrcRow[x];
        pSrcRow -= nSrcStride;
        pDstRow = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pDstRow) - nDstStride);
    }
}
