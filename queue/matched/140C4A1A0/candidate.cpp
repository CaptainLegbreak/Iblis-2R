extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct UI_1405F4570
{
    char pad0[0xB9];
    bool bEnabled;                          // 0xB9
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
struct Direction_1405FC1C0
{
    int nCount;
    char padding[252];
};
extern const Direction_1405FC1C0 g_00000001415CBD10[];   // 0x00000001415CBD10

struct sub_140C4A1A0_Point
{
    int nX;
    int nY;
};

struct Panel_1405F4570
{
    char pad0[0xC0];
    int nHeight;                            // 0xC0
    char padC4[0xD0 - 0xC4];
    int nWidth;                             // 0xD0
};

struct Sprite_1405F4570
{
    char pad0[0x10];
    unsigned int nFlags;                    // 0x10
    int nFrames;                            // 0x14
    unsigned int aOffsets[1];               // 0x18, byte offsets of the frame records
};

struct Source_1405F4570
{
    Panel_1405F4570* pPanel;                // 0x00
    Sprite_1405F4570* pSprite;              // 0x08
};

namespace
{
// Returns the size of a widget's image: the panel's size when the UI is enabled, otherwise the size of the sprite
// frame for nFrame (frames are grouped by the lowest set flag). Kept in this unit so the compiler knows which
// registers it leaves alone, as LTCG did.
// 0x00000001405F4570
__declspec(noinline) sub_140C4A1A0_Point* sub_00000001405F4570(Source_1405F4570* pSource, sub_140C4A1A0_Point* pResult, int nFrame)
{
    UI_1405F4570* pUI = (UI_1405F4570*)g_0000000141E076A8;
    *reinterpret_cast<unsigned long long*>(pResult) = 0;
    bool bEnabled = pUI ? pUI->bEnabled : g_0000000141DEF328 > 0.0f;
    if (bEnabled)
    {
        Panel_1405F4570* pPanel = pSource->pPanel;
        if (pPanel)
        {
            sub_140C4A1A0_Point tSize;
            tSize.nX = pPanel->nWidth;
            tSize.nY = pPanel->nHeight;
            *pResult = tSize;
        }
        return pResult;
    }
    Sprite_1405F4570* pSprite = pSource->pSprite;
    if (pSprite)
    {
        unsigned long long nGroup = 0;
        if (pSprite->nFlags)
        {
            unsigned long nBit = 0;
            _BitScanForward(&nBit, pSprite->nFlags);
            nGroup = nBit + 1;
        }
        int nIndex = g_00000001415CBD10[nGroup].nCount * pSprite->nFrames + nFrame;
        const char* pRecord = reinterpret_cast<const char*>(pSprite) + pSprite->aOffsets[nIndex];
        sub_140C4A1A0_Point tSize;
        tSize.nX = *reinterpret_cast<const int*>(pRecord + 4);
        tSize.nY = *reinterpret_cast<const int*>(pRecord + 8);
        *pResult = tSize;
    }
    return pResult;
}
}

struct sub_140C4A1A0_Widget
{
    char pad0[0x78];
    int nX;
    int nY;
    char pad80[0xC8 - 0x80];
    Source_1405F4570 tSource;               // 0xC8
};

// Copies the size of the widget's image into its own size.
// 0x0000000140C4A1A0
void sub_0000000140C4A1A0(sub_140C4A1A0_Widget* pWidget)
{
    sub_140C4A1A0_Point tTemp;
    sub_140C4A1A0_Point tPos = *sub_00000001405F4570(&pWidget->tSource, &tTemp, 0);
    pWidget->nX = tPos.nX;
    pWidget->nY = tPos.nY;
}
