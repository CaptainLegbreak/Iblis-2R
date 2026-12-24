extern const unsigned char g_00000001415EA3A8[32];
extern const unsigned char g_00000001415EA990[32];

struct PixelFormat_141048710
{
    unsigned int nType : 5;
    unsigned int nUnused : 2;
    unsigned int bWide : 1;
};

// Copies nRows pixel rows between two surfaces that share a pixel format, one pixel per row.
// The source step comes from the wide table when bit 7 of the format is set.
// 0x0000000141048710
void sub_0000000141048710(const PixelFormat_141048710* pSrcFormat, const unsigned char* pSrc,
                          const PixelFormat_141048710* pDstFormat, unsigned char* pDst, unsigned int nDstStride,
                          unsigned int nRows)
{
    unsigned int nFormat = *reinterpret_cast<const unsigned int*>(pSrcFormat);
    if (((nFormat ^ *reinterpret_cast<const unsigned int*>(pDstFormat)) & 0x1f) != 0)
        return;
    unsigned char nBytes = g_00000001415EA3A8[nFormat & 0x1f];
    unsigned char nSrcStride = ((static_cast<unsigned char>(nFormat >> 7) & 1) ? g_00000001415EA990 : g_00000001415EA3A8)[nFormat & 0x1f];
    for (unsigned int nRow = 0; nRow < nRows; ++nRow)
    {
        for (unsigned char i = 0; i < nBytes; ++i)
            pDst[i] = pSrc[i];
        pDst += nDstStride;
        pSrc += nSrcStride;
    }
}
