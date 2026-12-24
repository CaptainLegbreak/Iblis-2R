extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct FormatInfo_140F4A690
{
    unsigned int nMinSize;          // +0x00
    char pad04[0x1C];
};

extern const FormatInfo_140F4A690 g_00000001415793A4[];   // 0x00000001415793A4

struct Surface_140F4A610
{
    void* pData;                    // +0x00
    unsigned int nWidth;            // +0x08
    unsigned int nHeight;           // +0x0C
};

struct SurfaceDesc_140F4A610
{
    void* pData;                    // +0x00
    unsigned int nWidth;            // +0x08
    unsigned int nHeight;           // +0x0C
    int nFormat;                    // +0x10
};

bool sub_0000000140F47940(void* pSource, long long nFlags, void* pContext, SurfaceDesc_140F4A610* pDesc);   // 0x0000000140F47940
// iblis: differs the flags are 64-bit: this caller moves all of r9 into rdx (mov rdx, r11), which an int parameter does not give

// Fills the surface from pSource with the caller's flags; when that fails, clears the surface's memory instead.
// 0x0000000140F4A610
void sub_0000000140F4A610(Surface_140F4A610* pThis, void* pSource, void* pContext, long long nFlags)
{
    int nFormat;
    {
        SurfaceDesc_140F4A610 tDesc;
        tDesc.pData = pThis->pData;
        tDesc.nWidth = pThis->nWidth;
        tDesc.nFormat = 0x21;
        tDesc.nHeight = pThis->nHeight;
        if (sub_0000000140F47940(pSource, nFlags, pContext, &tDesc))
            return;
        nFormat = tDesc.nFormat;
    }
    unsigned int nSize = pThis->nWidth * pThis->nHeight;
    unsigned int nMinSize = g_00000001415793A4[nFormat + 1].nMinSize;
    memset(pThis->pData, 0, nSize <= nMinSize ? nMinSize : nSize);
}
