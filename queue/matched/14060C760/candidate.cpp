struct UI
{
    unsigned char unk00[0xB9];              // 0x00
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern "C" float __cdecl floorf(float fValue);   // 0x00000001415199D8

struct SpriteHD_14060C760
{
    unsigned char unk00[0xCC];              // 0x00
    int nFrames;                            // 0xCC
};
struct SpriteSD_14060C760
{
    unsigned char unk00[0x14];              // 0x00
    int nFrames;                            // 0x14
};
struct SpriteSet_14060C760
{
    SpriteHD_14060C760* pHD;                // 0x00
    SpriteSD_14060C760* pSD;                // 0x08
};

inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}

__forceinline int GetFrameCount(const SpriteSet_14060C760* pSprites)
{
    int nFrames = 1;
    if (SpriteMode_1405FC1C0())
    {
        if (pSprites->pHD)
            nFrames = pSprites->pHD->nFrames;
    }
    else if (pSprites->pSD)
        nFrames = pSprites->pSD->nFrames;
    return nFrames;
}

struct SpriteWidget_14060C760
{
    unsigned char unk00[0x88];              // 0x00
    SpriteSet_14060C760* pSprites;          // 0x88
    int nFrame;                             // 0x90
    unsigned char unk94[0xBC];              // 0x94
    float fFrameFraction;                   // 0x150

    void SetProgress(float fProgress);
};

// Shows the frame fProgress (0 to 1) of the way through the sprite, and the fraction of the next one.
// 0x000000014060C760
void SpriteWidget_14060C760::SetProgress(float fProgress)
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
