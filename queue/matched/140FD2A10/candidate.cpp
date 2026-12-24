// iblis: fp:fast
// Applies the fade to both layers of a frame when the source is in a supported format: each present layer is blended
// by the routine for its pixel format (0xC or other) with the current fade, or simply copied when the fade is 0;
// returns whether every flagged layer was handled.
struct Fade_140FD2A10
{
    char pad00[0x60];
    float fAmount;                          // 0x60
    float fLimit;                           // 0x64
};

struct Layer_140FD2A10
{
    void* pPixels;                          // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};

struct Layers_140FD2A10
{
    unsigned char nPending;                 // 0x00
    char pad01[7];
    Layer_140FD2A10 tFirst;                 // 0x08
    Layer_140FD2A10 tSecond;                // 0x18
};

struct Source_140FD2A10
{
    void* pData;                            // 0x00
    int nPlanes;                            // 0x08
    int nFormat;                            // 0x0C
};

// non-original: the layers still to do, kept in a one-member struct and used through a reference; a plain local
// takes other registers.
struct Pending_140FD2A10
{
    unsigned int nBits;
};

typedef void Blend_140FD2A10(void* pPixels, float fAmount, float fLimit, int nFormat, int nCount, void* pSource, void* pExtra, float fBias, bool bFlag);
Blend_140FD2A10 sub_0000000140FD4E60;   // 0x0000000140FD4E60
Blend_140FD2A10 sub_0000000140FD53C0;   // 0x0000000140FD53C0
Blend_140FD2A10 sub_0000000140FD5960;   // 0x0000000140FD5960
Blend_140FD2A10 sub_0000000140FD5CB0;   // 0x0000000140FD5CB0
Blend_140FD2A10 sub_0000000140FD6730;   // 0x0000000140FD6730
Blend_140FD2A10 sub_0000000140FD6BB0;   // 0x0000000140FD6BB0
struct Span_140F88E50;
void sub_0000000140F88E50(Span_140F88E50* pLayer);   // 0x0000000140F88E50

// 0x0000000140FD2A10
bool sub_0000000140FD2A10(Fade_140FD2A10* pFade, Layers_140FD2A10* pLayers, Source_140FD2A10* pSource)
{
    if (pSource->nFormat != 0xC && !(pSource->nFormat == 0 && pSource->nPlanes == 1))
        return false;

    float fAmount = pFade->fAmount;
    float fLimit = pFade->fLimit;
    if (fLimit >= fAmount)
        fLimit = 0.0f;

    Pending_140FD2A10 tPending;
    tPending.nBits = pLayers->nPending;
    unsigned int& nPending = tPending.nBits;
    Layer_140FD2A10& tFirst = pLayers->tFirst;
    if (tFirst.pPixels && tFirst.nCount)
    {
        if (fAmount == 0.0f)
            sub_0000000140F88E50((Span_140F88E50*)&tFirst);
        else if (fLimit > 0.0f)
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD4E60(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
            else
                sub_0000000140FD53C0(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
        }
        else
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD5960(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
            else
                sub_0000000140FD5CB0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
        }
        nPending &= ~1u;
    }

    Layer_140FD2A10& tSecond = pLayers->tSecond;
    if (tSecond.pPixels && tSecond.nCount)
    {
        if (tSecond.nFormat == 0xC)
            sub_0000000140FD6730(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, pSource->pData, nullptr, 0.0f, false);
        else
            sub_0000000140FD6BB0(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, pSource->pData, nullptr, 0.0f, false);
        nPending &= ~2u;
    }
    return nPending == 0;
}
