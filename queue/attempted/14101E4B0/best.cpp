// Draws a span through the given image when it has data and the frame index is in range (clamping the two bounds to
// be ordered and non-negative); clears the depth buffer instead when there is nothing to draw.
struct D2Buffer141022C80Strc
{
    unsigned int* pData;                // 0x00
    unsigned int nStride;               // 0x08
    unsigned int nCount;                // 0x0C
};
void sub_0000000141022C80(D2Buffer141022C80Strc* pBuffer);   // 0x0000000141022C80
struct Image_14101E4B0
{
    void* pPixels;                      // 0x00
    void* pPalette;                     // 0x08
    int* pFrames;                       // 0x10
    unsigned int nFrames;               // 0x18
};
bool sub_0000000141025110(D2Buffer141022C80Strc* pBuffer, Image_14101E4B0* pImage, void* pTarget, void* pContext, int nMode, int nFirst, int nLast, int nUnused, int nFrame, void* pOptions);   // 0x0000000141025110
template <class T> inline const T& Min_14101E4B0(const T& a, const T& b) { return b < a ? b : a; }
template <class T> inline const T& Max_14101E4B0(const T& a, const T& b) { return a < b ? b : a; }
// 0x000000014101E4B0
void sub_000000014101E4B0(D2Buffer141022C80Strc* pBuffer, Image_14101E4B0* pImage, void* pTarget, void* pContext, int nMode, int nStart, int nEnd, unsigned int nFrame, void* pOptions)
{
    if (pImage && pImage->pPixels && pImage->pPalette && nFrame < pImage->nFrames)
    {
        int nValue = pImage->pFrames[nFrame];
        const int nZero = 0;
        int nFirst = Max_14101E4B0(Min_14101E4B0(nStart, nEnd), nZero);
        int nLast = Max_14101E4B0(Max_14101E4B0(nStart, nEnd), nZero);
        if (sub_0000000141025110(pBuffer, pImage, pTarget, pContext, nMode, nFirst, nLast, 0, nValue, pOptions))
            return;
    }
    sub_0000000141022C80(pBuffer);
}
