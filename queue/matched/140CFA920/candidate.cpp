struct Image_140CFA920
{
    char pad000[0x7C4];
    int nFormat;                    // 0x7C4
    int nWidth;                     // 0x7C8
    char pad7CC[4];
    int nPitch;                     // 0x7D0
    int nHeight;                    // 0x7D4
    char pad7D8[0x96A0 - 0x7D8];
    int nMipCount;                  // 0x96A0
};

// Reports the image's properties into whichever outputs are given, and the bits per pixel of its format
// (nothing for unknown formats and format 14). Always returns 0.
// 0x0000000140CFA920
int sub_0000000140CFA920(Image_140CFA920* pImage, int* pWidth, int* pFormat, int* pHeight, int* pPitch, int* pMipCount,
    int* pBitsPerPixel)
{
    if (pWidth)
        *pWidth = pImage->nWidth;
    if (pFormat)
        *pFormat = pImage->nFormat;
    if (pHeight)
        *pHeight = pImage->nHeight;
    if (pPitch)
        *pPitch = pImage->nPitch;
    if (pMipCount)
        *pMipCount = pImage->nMipCount;
    if (pBitsPerPixel)
    {
        switch (pImage->nFormat)
        {
        case 1:
            *pBitsPerPixel = 8;
            return 0;
        case 2:
            *pBitsPerPixel = 16;
            return 0;
        case 3:
            *pBitsPerPixel = 24;
            return 0;
        case 4:
        case 5:
            *pBitsPerPixel = 32;
            return 0;
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
        case 16:
            *pBitsPerPixel = 0;
            break;
        case 14:
            break;
        }
    }
    return 0;
}
