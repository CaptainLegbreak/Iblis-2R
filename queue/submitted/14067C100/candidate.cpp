struct UI
{
    unsigned char unk00[0xB9];              // 0x00
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern "C" float __cdecl floorf(float fValue);   // 0x00000001415A8098

struct SpriteHD_14067C100
{
    unsigned char unk00[0xCC];              // 0x00
    int nFrames;                            // 0xCC
};
struct SpriteSD_14067C100
{
    unsigned char unk00[0x14];              // 0x00
    int nFrames;                            // 0x14
};
struct SpriteSet_14067C100
{
    SpriteHD_14067C100* pHD;                // 0x00
    SpriteSD_14067C100* pSD;                // 0x08
};

inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}

__forceinline int GetFrameCount(const SpriteSet_14067C100* pSprites)
{
    int nFrames = 1;
    if (SpriteMode_14066BB00())
    {
        if (pSprites->pHD)
            nFrames = pSprites->pHD->nFrames;
    }
    else if (pSprites->pSD)
        nFrames = pSprites->pSD->nFrames;
    return nFrames;
}

struct SpriteWidget_14067C100
{
    unsigned char unk00[0x88];              // 0x00
    SpriteSet_14067C100* pSprites;          // 0x88
    int nFrame;                             // 0x90
    unsigned char unk94[0xBC];              // 0x94
    float fFrameFraction;                   // 0x150

    void SetProgress(float fProgress);
};

// Shows the frame fProgress (0 to 1) of the way through the sprite, and the fraction of the next one.
// 0x000000014067C100
void SpriteWidget_14067C100::SetProgress(float fProgress)
{
    if (!pSprites)
        return;
    if (fProgress >= 1.0f)
    {
        int nLast = GetFrameCount(pSprites) - 1;
        fFrameFraction = 1.0f;
        nFrame = nLast;
    }
    else if (fProgress <= 0.0f)
    {
        fFrameFraction = 0.0f;
        nFrame = 0;
    }
    else
    {
        float fFrame = (float)GetFrameCount(pSprites) * fProgress;
        float fWhole = floorf(fFrame);
        fFrameFraction = fFrame - fWhole;
        nFrame = (int)fWhole;
    }
}
