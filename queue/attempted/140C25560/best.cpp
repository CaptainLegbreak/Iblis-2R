// Draws a bottom-up image into the target at (x, y) after the target's offset: clips the rows against the target
// and the image, then hands the rows to the blit routine for the target's pixel format.
struct Surface_140C25560
{
    char pad00[0x08];
    int nHeight;                            // 0x08
    int nOffsetX;                           // 0x0C
    int nOffsetY;                           // 0x10
};

struct Format_140C25560
{
    char pad00[0x08];
    int nFormat;                            // 0x08
};

typedef void (*BlitFn_140C25560)(Surface_140C25560* pSurface, unsigned char* pSrc, int nX, int n4, int n5, int nPitch,
                                 int nSkipRows, int nRows, void* p9, void* p10, void* pContext);
extern BlitFn_140C25560 const g_00000001415CBD00[];   // 0x00000001415CBD00

struct Target_140C25560
{
    char pad00[0x40];
    Format_140C25560* pFormat;              // 0x40
    char pad48[0x08];
    Surface_140C25560* pSurface;            // 0x50
};

// 0x0000000140C25560
void sub_0000000140C25560(Target_140C25560* pThis, int nX, int nY, int n4, int n5, unsigned char* pImage, int nHeight,
                          int nPitch, int n9, int n10, void* pContext)
{
    Surface_140C25560* pSurface = pThis->pSurface;
    int nSkip = 0;
    Format_140C25560* pFormat = pThis->pFormat;
    nY += pSurface->nOffsetY;
    nX += pSurface->nOffsetX;
    int nRows = nY - pSurface->nHeight < 0 ? nY + 1 : pSurface->nHeight;
    if (nRows <= 0)
        return;
    if (nY >= nHeight)
    {
        nSkip = nY - nHeight + 1;
        nRows -= nSkip;
        if (nRows <= 0)
            return;
    }
    int nRow = nHeight - 1;
    if (nX < 0 || nRow < 0)
        return;
    int nIndex = 0;
    unsigned char* pSrc = pImage + (unsigned int)(nRow * nPitch) + nX;
    if (pFormat)
        nIndex = pFormat->nFormat;
    BlitFn_140C25560 pfnBlit = g_00000001415CBD00[nIndex];
    pfnBlit(pSurface, pSrc, nX, 0, 0, nPitch, nSkip, nRows, 0, 0, pContext);
}
