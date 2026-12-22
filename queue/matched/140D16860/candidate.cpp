struct Frame_140D16450
{
    int nFormat;                            // 0x00
    char unk04[0x14];                       // 0x04
    unsigned int nWidth;                    // 0x18
    unsigned int nHeight;                   // 0x1C
};
struct Pixels_140D16450
{
    char unk00[0x24];                       // 0x00
    unsigned int nWidth;                    // 0x24
    unsigned int nHeight;                   // 0x28
};
struct Context_140D166C0
{
    char aData[0x38];
};
Frame_140D16450* sub_0000000140D166C0(const void* pData, unsigned long long nSize, Context_140D166C0* pContext);   // 0x0000000140D166C0

struct Texture_140D16450
{
    char unk00[8];                          // 0x00
    Context_140D166C0 tColor;               // 0x08
    Context_140D166C0 tAlpha;               // 0x40
    bool bAlpha;                            // 0x78
    Pixels_140D16450* pPixels;              // 0x80

    void Upload(const Frame_140D16450* pFrame);   // 0x0000000140D16450
    bool Decode(const void* pColor, unsigned long long nColorSize, const void* pAlpha, unsigned long long nAlphaSize);
};
void sub_0000000140D158C0(Texture_140D16450* pTexture, const Frame_140D16450* pFrame);   // 0x0000000140D158C0
void sub_0000000140D15FB0(Texture_140D16450* pTexture, const Frame_140D16450* pFrame, const Frame_140D16450* pAlpha);   // 0x0000000140D15FB0

// Decodes the next color and alpha frames and converts them into the texture's pixels.
// 0x0000000140D16860
bool Texture_140D16450::Decode(const void* pColor, unsigned long long nColorSize, const void* pAlpha, unsigned long long nAlphaSize)
{
    if (!pPixels)
        return false;
    Frame_140D16450* pAlphaFrame = nullptr;
    if (pAlpha)
        pAlphaFrame = sub_0000000140D166C0(pAlpha, nAlphaSize, &tAlpha);
    Frame_140D16450* pFrame = sub_0000000140D166C0(pColor, nColorSize, &tColor);
    if (!pFrame)
        return false;
    pPixels->nWidth = pFrame->nWidth;
    pPixels->nHeight = pFrame->nHeight;
    if (pFrame->nFormat == 0x102)
    {
        if (bAlpha && pAlphaFrame)
            sub_0000000140D15FB0(this, pFrame, pAlphaFrame);
        else
            sub_0000000140D158C0(this, pFrame);
    }
    else if (pFrame->nFormat == 0x106)
    {
        Upload(pFrame);
    }
    return true;
}
