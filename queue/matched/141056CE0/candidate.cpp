// iblis: fp:fast
// Applies the fade to both layers of a frame when the source is in a supported format: each present layer is blended
// by the routine for its pixel format (0xC or other) with the current fade, or simply copied when the fade is 0;
// returns whether every flagged layer was handled.
struct Fade_141056CE0
{
    char pad00[0x60];
    float fAmount;                          // 0x60
    float fLimit;                           // 0x64
};

struct Layer_141056CE0
{
    void* pPixels;                          // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};

struct Layers_141056CE0
{
    unsigned char nPending;                 // 0x00
    char pad01[7];
    Layer_141056CE0 tFirst;                 // 0x08
    Layer_141056CE0 tSecond;                // 0x18
};

struct Source_141056CE0
{
    void* pData;                            // 0x00
    int nPlanes;                            // 0x08
    int nFormat;                            // 0x0C
};

// non-original: the layers still to do, kept in a one-member struct and used through a reference; a plain local
// takes other registers.
struct Pending_141056CE0
{
    unsigned int nBits;
};

typedef void Blend_141056CE0(void* pPixels, float fAmount, float fLimit, int nFormat, int nCount, void* pSource, void* pExtra, float fBias, bool bFlag);
Blend_141056CE0 sub_0000000141059130;   // 0x0000000141059130
Blend_141056CE0 sub_0000000141059690;   // 0x0000000141059690
Blend_141056CE0 sub_0000000141059C30;   // 0x0000000141059C30
Blend_141056CE0 sub_0000000141059F80;   // 0x0000000141059F80
Blend_141056CE0 sub_000000014105AA00;   // 0x000000014105AA00
Blend_141056CE0 sub_000000014105AE80;   // 0x000000014105AE80
struct Span_14100D120;
void sub_000000014100D120(Span_14100D120* pLayer);   // 0x000000014100D120

// 0x0000000141056CE0
bool sub_0000000141056CE0(Fade_141056CE0* pFade, Layers_141056CE0* pLayers, Source_141056CE0* pSource)
{
    if (pSource->nFormat != 0xC && !(pSource->nFormat == 0 && pSource->nPlanes == 1))
        return false;

    float fAmount = pFade->fAmount;
    float fLimit = pFade->fLimit;
    if (fLimit >= fAmount)
        fLimit = 0.0f;

    Pending_141056CE0 tPending;
    tPending.nBits = pLayers->nPending;
    unsigned int& nPending = tPending.nBits;
    Layer_141056CE0& tFirst = pLayers->tFirst;
    if (tFirst.pPixels && tFirst.nCount)
    {
        if (fAmount == 0.0f)
            sub_000000014100D120((Span_14100D120*)&tFirst);
        else if (fLimit > 0.0f)
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000141059130(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
            else
                sub_0000000141059690(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
        }
        else
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000141059C30(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
            else
                sub_0000000141059F80(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
        }
        nPending &= ~1u;
    }

    Layer_141056CE0& tSecond = pLayers->tSecond;
    if (tSecond.pPixels && tSecond.nCount)
    {
        if (tSecond.nFormat == 0xC)
            sub_000000014105AA00(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, pSource->pData, nullptr, 0.0f, false);
        else
            sub_000000014105AE80(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, pSource->pData, nullptr, 0.0f, false);
        nPending &= ~2u;
    }
    return nPending == 0;
}
