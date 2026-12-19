extern const unsigned char g_00000001416D2588[32];
extern const unsigned char g_00000001416D28E0[32];

// Copies nRows pixels between two surfaces that share a pixel format; the destination step comes from
// the wide table when bit 7 of the destination format is set.
// 0x00000001410CC940
void sub_00000001410CC940(const unsigned int* pSrcFormat, const unsigned char* pSrc, unsigned int nSrcStride,
                          const unsigned int* pDstFormat, unsigned char* pDst, unsigned int nRows)
{
    unsigned int nSrc = *pSrcFormat;
    unsigned int nDst = *pDstFormat;
    if (((nDst ^ nSrc) & 0x1f) != 0)
        return;
    unsigned char nBytes = g_00000001416D2588[nSrc & 0x1f];
    unsigned char nDstStride = ((static_cast<unsigned char>(nDst >> 7) & 1) ? g_00000001416D28E0 : g_00000001416D2588)[nDst & 0x1f];
    for (unsigned int nRow = 0; nRow < nRows; ++nRow)
    {
        for (unsigned char i = 0; i < nBytes; ++i)
            pDst[i] = pSrc[i];
        pDst += nDstStride;
        pSrc += nSrcStride;
    }
}
