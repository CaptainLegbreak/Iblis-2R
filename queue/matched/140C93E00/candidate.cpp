struct Frame_140C939F0
{
    int nFormat;                            // 0x00
    char unk04[0x14];                       // 0x04
    unsigned int nWidth;                    // 0x18
    unsigned int nHeight;                   // 0x1C
};
struct Pixels_140C939F0
{
    char unk00[0x24];                       // 0x00
    unsigned int nWidth;                    // 0x24
    unsigned int nHeight;                   // 0x28
};
struct Context_140C93C60
{
    char aData[0x38];
};
Frame_140C939F0* sub_0000000140C93C60(const void* pData, unsigned long long nSize, Context_140C93C60* pContext);   // 0x0000000140C93C60

struct Texture_140C939F0
{
    char unk00[8];                          // 0x00
    Context_140C93C60 tColor;               // 0x08
    Context_140C93C60 tAlpha;               // 0x40
    bool bAlpha;                            // 0x78
    Pixels_140C939F0* pPixels;              // 0x80

    void Upload(const Frame_140C939F0* pFrame);   // 0x0000000140C939F0
    bool Decode(const void* pColor, unsigned long long nColorSize, const void* pAlpha, unsigned long long nAlphaSize);
};
void sub_0000000140C92E60(Texture_140C939F0* pTexture, const Frame_140C939F0* pFrame);   // 0x0000000140C92E60
void sub_0000000140C93550(Texture_140C939F0* pTexture, const Frame_140C939F0* pFrame, const Frame_140C939F0* pAlpha);   // 0x0000000140C93550

// Decodes the next color and alpha frames and converts them into the texture's pixels.
// 0x0000000140C93E00
bool Texture_140C939F0::Decode(const void* pColor, unsigned long long nColorSize, const void* pAlpha, unsigned long long nAlphaSize)
{
    if (!pPixels)
        return false;
    Frame_140C939F0* pAlphaFrame = nullptr;
    if (pAlpha)
        pAlphaFrame = sub_0000000140C93C60(pAlpha, nAlphaSize, &tAlpha);
    Frame_140C939F0* pFrame = sub_0000000140C93C60(pColor, nColorSize, &tColor);
    if (!pFrame)
        return false;
    pPixels->nWidth = pFrame->nWidth;
    pPixels->nHeight = pFrame->nHeight;
    if (pFrame->nFormat == 0x102)
    {
        if (bAlpha && pAlphaFrame)
            sub_0000000140C93550(this, pFrame, pAlphaFrame);
        else
            sub_0000000140C92E60(this, pFrame);
    }
    else if (pFrame->nFormat == 0x106)
    {
        Upload(pFrame);
    }
    return true;
}
