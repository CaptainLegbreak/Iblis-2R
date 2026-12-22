extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct FormatInfo_140FCE960
{
    unsigned int nMinSize;          // +0x00
    char pad04[0x1C];
};

extern const FormatInfo_140FCE960 g_000000014165B144[];   // 0x000000014165B144

struct Surface_140FCE8E0
{
    void* pData;                    // +0x00
    unsigned int nWidth;            // +0x08
    unsigned int nHeight;           // +0x0C
};

struct SurfaceDesc_140FCE8E0
{
    void* pData;                    // +0x00
    unsigned int nWidth;            // +0x08
    unsigned int nHeight;           // +0x0C
    int nFormat;                    // +0x10
};

bool sub_0000000140FCBC10(void* pSource, long long nFlags, void* pContext, SurfaceDesc_140FCE8E0* pDesc);   // 0x0000000140FCBC10
// iblis: differs the flags are 64-bit: this caller moves all of r9 into rdx (mov rdx, r11), which an int parameter does not give

// Fills the surface from pSource with the caller's flags; when that fails, clears the surface's memory instead.
// 0x0000000140FCE8E0
void sub_0000000140FCE8E0(Surface_140FCE8E0* pThis, void* pSource, void* pContext, long long nFlags)
{
    int nFormat;
    {
        SurfaceDesc_140FCE8E0 tDesc;
        tDesc.pData = pThis->pData;
        tDesc.nWidth = pThis->nWidth;
        tDesc.nFormat = 0x21;
        tDesc.nHeight = pThis->nHeight;
        if (sub_0000000140FCBC10(pSource, nFlags, pContext, &tDesc))
            return;
        nFormat = tDesc.nFormat;
    }
    unsigned int nSize = pThis->nWidth * pThis->nHeight;
    unsigned int nMinSize = g_000000014165B144[nFormat + 1].nMinSize;
    memset(pThis->pData, 0, nSize <= nMinSize ? nMinSize : nSize);
}
