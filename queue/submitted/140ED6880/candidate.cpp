// Converts a float image to int pixels (truncating), row by row from the last row up; pitches are in bytes.
// 0x0000000140ED6880
void sub_0000000140ED6880(const unsigned char* pSrc, unsigned int nSrcPitch, unsigned char* pDst, unsigned int nDstPitch,
                          unsigned int nWidth, unsigned int nHeight)
{
    const unsigned char* pSrcRow = pSrc + (nHeight - 1) * nSrcPitch;
    unsigned char* pDstRow = pDst + (nHeight - 1) * nDstPitch;
    for (unsigned int y = 0; y < nHeight; ++y)
    {
        const float* pFrom = (const float*)pSrcRow;
        int* pTo = (int*)pDstRow;
        for (unsigned int x = 0; x < nWidth; ++x)
            pTo[x] = (int)pFrom[x];
        pSrcRow -= nSrcPitch;
        pDstRow -= nDstPitch;
    }
}
