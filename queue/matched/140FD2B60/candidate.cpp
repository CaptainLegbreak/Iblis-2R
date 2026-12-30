// iblis: fp:fast
// Applies a two-part fade to the two layers of a frame when the source is in a supported format: the first layer is
// cleared when the fade is 0 and otherwise blended by the routine for its pixel format, weighed by area when both
// parts count; the second one is handed on. Returns whether every flagged layer was handled.
struct Fade_140FD2B60
{
    char pad00[0x60];
    float fAmount;                          // 0x60
    float fLimit;                           // 0x64
};

struct Layer_140FD2B60
{
    void* pPixels;                          // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};

struct Layers_140FD2B60
{
    unsigned char nPending;                 // 0x00
    char pad01[7];
    Layer_140FD2B60 tFirst;                 // 0x08
    Layer_140FD2B60 tSecond;                // 0x18
};

struct Source_140FD2B60
{
    void* pData;                            // 0x00
    int nPlanes;                            // 0x08
    int nFormat;                            // 0x0C
};

// non-original: the layers still to do, kept in a one-member struct and used through a reference; a plain local
// takes other registers.
struct Pending_140FD2B60
{
    unsigned int nBits;
};

typedef void Blend_140FD2B60(void* pPixels, float fAmount, float fLimit, int nFormat, int nCount, void* pSource, void* pExtra, float fBias, bool bFlag);
Blend_140FD2B60 sub_0000000140FD6730;   // 0x0000000140FD6730
Blend_140FD2B60 sub_0000000140FD6BB0;   // 0x0000000140FD6BB0
Blend_140FD2B60 sub_0000000140FD6050;   // 0x0000000140FD6050
Blend_140FD2B60 sub_0000000140FD63A0;   // 0x0000000140FD63A0
void sub_0000000140FD2940(void* pPixels, void* pSource, int nCount, int nFormat, float fAmount, float fLimit, bool bSingle);   // 0x0000000140FD2940
struct Span_140F88E50;
void sub_0000000140F88E50(Span_140F88E50* pLayer);   // 0x0000000140F88E50

// 0x0000000140FD2B60
bool sub_0000000140FD2B60(Fade_140FD2B60* pFade, Layers_140FD2B60* pLayers, Source_140FD2B60* pSource)
{
    if (pSource->nFormat != 0xC && pSource->nPlanes != 1)
        return false;

    float fAmount = pFade->fAmount;
    float fLimit = pFade->fLimit;
    if (fLimit >= fAmount)
        fLimit = 0.0f;

    Pending_140FD2B60 tPending;
    tPending.nBits = pLayers->nPending;
    unsigned int& nPending = tPending.nBits;
    Layer_140FD2B60& tFirst = pLayers->tFirst;
    if (tFirst.pPixels && tFirst.nCount)
    {
        if (fAmount == 0.0f)
            sub_0000000140F88E50((Span_140F88E50*)&tFirst);
        else if (fLimit == 0.0f)
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD6730(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
            else
                sub_0000000140FD6BB0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, 0.0f, false);
        }
        else
        {
            const float fAreaA = 12.566371f * fAmount * fAmount;
            const float fAreaB = 12.566371f * fLimit * fLimit;
            const float fWeight = fAreaB / (fAreaA + fAreaB);
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD6050(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, fWeight, false);
            else
                sub_0000000140FD63A0(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, pSource->pData, nullptr, fWeight, false);
        }
        nPending &= ~1u;
    }

    Layer_140FD2B60& tSecond = pLayers->tSecond;
    if (tSecond.pPixels && tSecond.nCount)
    {
        sub_0000000140FD2940(tSecond.pPixels, pSource->pData, tSecond.nCount, tSecond.nFormat, fAmount, fLimit, false);
        nPending &= ~2u;
    }
    return nPending == 0;
}
