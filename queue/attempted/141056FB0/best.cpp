// iblis: fp:fast
struct Fade_141056FB0
{
    char pad00[0x60];
    float fAmount;                          // 0x60
    float fLimit;                           // 0x64
};

struct Layer_141056FB0
{
    void* pPixels;                          // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};

struct Layers_141056FB0
{
    char pad00[8];                          // 0x00
    Layer_141056FB0 tFirst;                 // 0x08
    Layer_141056FB0 tSecond;                // 0x18
    char pad28[0x88 - 0x28];
    void* pExtra;                           // 0x88
};

typedef void Blend_141056FB0(void* pPixels, float fAmount, float fLimit, int nFormat, int nCount, void* pSource, void* pExtra, float fBias, bool bFlag);
Blend_141056FB0 sub_000000014105B360;   // 0x000000014105B360
Blend_141056FB0 sub_000000014105B990;   // 0x000000014105B990
Blend_141056FB0 sub_000000014105BFE0;   // 0x000000014105BFE0
Blend_141056FB0 sub_000000014105C6D0;   // 0x000000014105C6D0
Blend_141056FB0 sub_000000014105CDB0;   // 0x000000014105CDB0
Blend_141056FB0 sub_000000014105D2A0;   // 0x000000014105D2A0

// Clears both layers of a frame: the first with the fade's amount and limit, the second in full. Returns whether there was
// anything to do.
// 0x0000000141056FB0
bool sub_0000000141056FB0(const Fade_141056FB0* pFade, const Layers_141056FB0* pLayers)
{
    const float fAmount = pFade->fAmount;
    const float fLimit = pFade->fLimit;
    void* const pExtra = pLayers->pExtra;
    const Layer_141056FB0 tSecond = pLayers->tSecond;
    const Layer_141056FB0 tFirst = pLayers->tFirst;
    if (fLimit > 0.0f)
    {
        if (fLimit == fAmount)
        {
            if (tFirst.nFormat == 0xC)
                sub_000000014105B360(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
            else
                sub_000000014105B990(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        }
        else
        {
            if (tFirst.nFormat == 0xC)
                sub_000000014105BFE0(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
            else
                sub_000000014105C6D0(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        }
    }
    else
    {
        if (tFirst.nFormat == 0xC)
            sub_000000014105CDB0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        else
            sub_000000014105D2A0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
    }
    if (tSecond.nFormat == 0xC)
        sub_000000014105B360(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pExtra, 0.0f, false);
    else
        sub_000000014105B990(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pExtra, 0.0f, false);
    return (tFirst.pPixels && tFirst.nCount) || (tSecond.pPixels && tSecond.nCount);
}
