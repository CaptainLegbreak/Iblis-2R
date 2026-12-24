// iblis: fp:fast
struct Fade_140FD2CE0
{
    char pad00[0x60];
    float fAmount;                          // 0x60
    float fLimit;                           // 0x64
};

struct Layer_140FD2CE0
{
    void* pPixels;                          // 0x00
    int nCount;                             // 0x08
    int nFormat;                            // 0x0C
};

struct Layers_140FD2CE0
{
    char pad00[8];                          // 0x00
    Layer_140FD2CE0 tFirst;                 // 0x08
    Layer_140FD2CE0 tSecond;                // 0x18
    char pad28[0x88 - 0x28];
    void* pExtra;                           // 0x88
};

typedef void Blend_140FD2CE0(void* pPixels, float fAmount, float fLimit, int nFormat, int nCount, void* pSource, void* pExtra, float fBias, bool bFlag);
Blend_140FD2CE0 sub_0000000140FD7090;   // 0x0000000140FD7090
Blend_140FD2CE0 sub_0000000140FD76C0;   // 0x0000000140FD76C0
Blend_140FD2CE0 sub_0000000140FD7D10;   // 0x0000000140FD7D10
Blend_140FD2CE0 sub_0000000140FD8400;   // 0x0000000140FD8400
Blend_140FD2CE0 sub_0000000140FD8AE0;   // 0x0000000140FD8AE0
Blend_140FD2CE0 sub_0000000140FD8FD0;   // 0x0000000140FD8FD0

// Clears both layers of a frame: the first with the fade's amount and limit, the second in full. Returns whether there was
// anything to do.
// 0x0000000140FD2CE0
bool sub_0000000140FD2CE0(const Fade_140FD2CE0* pFade, const Layers_140FD2CE0* pLayers)
{
    const float fAmount = pFade->fAmount;
    const float fLimit = pFade->fLimit;
    void* const pExtra = pLayers->pExtra;
    const Layer_140FD2CE0 tSecond = pLayers->tSecond;
    const Layer_140FD2CE0 tFirst = pLayers->tFirst;
    if (fLimit > 0.0f)
    {
        if (fLimit == fAmount)
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD7090(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
            else
                sub_0000000140FD76C0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        }
        else
        {
            if (tFirst.nFormat == 0xC)
                sub_0000000140FD7D10(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
            else
                sub_0000000140FD8400(tFirst.pPixels, fAmount, fLimit, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        }
    }
    else
    {
        if (tFirst.nFormat == 0xC)
            sub_0000000140FD8AE0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
        else
            sub_0000000140FD8FD0(tFirst.pPixels, fAmount, 0.0f, tFirst.nFormat, tFirst.nCount, nullptr, pExtra, 0.0f, false);
    }
    if (tSecond.nFormat == 0xC)
        sub_0000000140FD7090(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pExtra, 0.0f, false);
    else
        sub_0000000140FD76C0(tSecond.pPixels, 1.0f, 0.0f, tSecond.nFormat, tSecond.nCount, nullptr, pExtra, 0.0f, false);
    return (tFirst.pPixels && tFirst.nCount) || (tSecond.pPixels && tSecond.nCount);
}
