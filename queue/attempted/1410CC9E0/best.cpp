extern const unsigned char g_00000001416D2588[32];
extern const unsigned char g_00000001416D28E0[32];

struct PixelFormat_1410CC9E0
{
    unsigned int nType : 5;
    unsigned int nUnused : 2;
    unsigned int bWide : 1;
};

// Copies nRows pixel rows between two surfaces that share a pixel format, one pixel per row.
// The source step comes from the wide table when bit 7 of the format is set.
// 0x00000001410CC9E0
void sub_00000001410CC9E0(const PixelFormat_1410CC9E0* pSrcFormat, const unsigned char* pSrc,
                          const PixelFormat_1410CC9E0* pDstFormat, unsigned char* pDst, unsigned int nDstStride,
                          unsigned int nRows)
{
    unsigned int nFormat = *reinterpret_cast<const unsigned int*>(pSrcFormat);
    if (((nFormat ^ *reinterpret_cast<const unsigned int*>(pDstFormat)) & 0x1f) != 0)
        return;
    unsigned char nBytes = g_00000001416D2588[nFormat & 0x1f];
    unsigned char nSrcStride = ((static_cast<unsigned char>(nFormat >> 7) & 1) ? g_00000001416D28E0 : g_00000001416D2588)[nFormat & 0x1f];
    for (unsigned int nRow = 0; nRow < nRows; ++nRow)
    {
        for (unsigned char i = 0; i < nBytes; ++i)
            pDst[i] = pSrc[i];
        pDst += nDstStride;
        pSrc += nSrcStride;
    }
}
