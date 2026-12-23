extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct UI_140663EB0
{
    char pad0[0xB9];
    bool bEnabled;                          // 0xB9
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
// iblis: differs only the enabled flag at 0xB9 is read here
extern float g_0000000141EDE590;   // 0x0000000141EDE590
struct Direction_14066BB00
{
    int nCount;
    char padding[252];
};
extern const Direction_14066BB00 g_00000001416B2480[];   // 0x00000001416B2480

struct sub_140CC53F0_Point
{
    int nX;
    int nY;
};

struct Panel_140663EB0
{
    char pad0[0xC0];
    int nHeight;                            // 0xC0
    char padC4[0xD0 - 0xC4];
    int nWidth;                             // 0xD0
};

struct Sprite_140663EB0
{
    char pad0[0x10];
    unsigned int nFlags;                    // 0x10
    int nFrames;                            // 0x14
    unsigned int aOffsets[1];               // 0x18, byte offsets of the frame records
};

struct Source_140663EB0
{
    Panel_140663EB0* pPanel;                // 0x00
    Sprite_140663EB0* pSprite;              // 0x08
};

namespace
{
// Returns the size of a widget's image: the panel's size when the UI is enabled, otherwise the size of the sprite
// frame for nFrame (frames are grouped by the lowest set flag). Kept in this unit so the compiler knows which
// registers it leaves alone, as LTCG did.
// 0x0000000140663EB0
__declspec(noinline) sub_140CC53F0_Point* sub_0000000140663EB0(Source_140663EB0* pSource, sub_140CC53F0_Point* pResult, int nFrame)
{
    UI_140663EB0* pUI = (UI_140663EB0*)g_0000000141EF6910;
    *reinterpret_cast<unsigned long long*>(pResult) = 0;
    bool bEnabled = pUI ? pUI->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bEnabled)
    {
        Panel_140663EB0* pPanel = pSource->pPanel;
        if (pPanel)
        {
            sub_140CC53F0_Point tSize;
            tSize.nX = pPanel->nWidth;
            tSize.nY = pPanel->nHeight;
            *pResult = tSize;
        }
        return pResult;
    }
    Sprite_140663EB0* pSprite = pSource->pSprite;
    if (pSprite)
    {
        unsigned long long nGroup = 0;
        if (pSprite->nFlags)
        {
            unsigned long nBit = 0;
            _BitScanForward(&nBit, pSprite->nFlags);
            nGroup = nBit + 1;
        }
        int nIndex = g_00000001416B2480[nGroup].nCount * pSprite->nFrames + nFrame;
        const char* pRecord = reinterpret_cast<const char*>(pSprite) + pSprite->aOffsets[nIndex];
        sub_140CC53F0_Point tSize;
        tSize.nX = *reinterpret_cast<const int*>(pRecord + 4);
        tSize.nY = *reinterpret_cast<const int*>(pRecord + 8);
        *pResult = tSize;
    }
    return pResult;
}
}

struct sub_140CC53F0_Widget
{
    char pad0[0x78];
    int nX;
    int nY;
    char pad80[0xC8 - 0x80];
    Source_140663EB0 tSource;               // 0xC8
};

// Copies the size of the widget's image into its own size.
// 0x0000000140CC53F0
void sub_0000000140CC53F0(sub_140CC53F0_Widget* pWidget)
{
    sub_140CC53F0_Point tTemp;
    sub_140CC53F0_Point tPos = *sub_0000000140663EB0(&pWidget->tSource, &tTemp, 0);
    pWidget->nX = tPos.nX;
    pWidget->nY = tPos.nY;
}
