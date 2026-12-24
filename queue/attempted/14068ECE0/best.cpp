// 0x000000014068ECE0  D2UI (widget UI): lays a full-screen widget out inside the safe screen area. The widget's
// position and the screen size come from the safe area; when it scales (+0xB9) its height becomes 2160 virtual pixels,
// the scale is the screen height over 2160, and its width is either 4:3 of its height (when the 0x141EDE590 setting is
// not positive and the UI is up) or the scaled screen width capped at 4560; it is then centered horizontally.

#include <intrin.h>

struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct UI_14068ECE0
{
    char aUnknown000[0xD8];
    bool bD8;                                          // +0xD8
};

extern float g_0000000141EDE590;           // 0x0000000141EDE590
extern char g_0000000141EBE4B7;            // 0x0000000141EBE4B7
extern UI_14068ECE0* g_0000000141EF6910;   // 0x0000000141EF6910

float sub_0000000140655E30();                                  // 0x0000000140655E30
D2UIRectStrc sub_0000000140655F20(float fSafePercent);         // 0x0000000140655F20

namespace
{
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80
    char _unk0x84[0x35];
    bool bScaled;                                      // +0xB9
    char _unk0xBA[0x2];
    D2UIPointStrc tScreenSize;                         // +0xBC

    D2UIRectStrc GetRect() const;                      // 0x0000000140667940
    D2UIRectStrc GetRectInline() const;
    void sub_000000014068ECE0();
};

}   // namespace

// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

// iblis: differs GetRect's first level inlined at this function's calls, as in the original
inline D2UIRectStrc D2UIWidgetStrc::GetRectInline() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

inline bool IsUiUp_14068ECE0()
{
    return g_0000000141EBE4B7 && g_0000000141EF6910 && !g_0000000141EF6910->bD8;
}

// 0x000000014068ECE0
void D2UIWidgetStrc::sub_000000014068ECE0()
{
    const D2UIRectStrc tSafe = sub_0000000140655F20(sub_0000000140655E30());
    const int nX = tSafe.tPosition.nX;
    const int nY = tSafe.tPosition.nY;
    tScreenSize = D2UIPointStrc(tSafe.tSize.nX, tSafe.tSize.nY);
    tRect.tPosition.nX = nX;
    tRect.tPosition.nY = nY;
    _ReadWriteBarrier();
    if (bScaled)
    {
        tRect.tSize.nY = 2160;
        const float fNewScale = (float)tScreenSize.nY / 2160.0f;
        fScale = fNewScale;
        int nWidth = (int)((float)tScreenSize.nX / fNewScale + 0.5f);
        const bool bNoSetting = !(g_0000000141EDE590 > 0.0f);
        const bool bUiUp = IsUiUp_14068ECE0();
        if (bNoSetting && bUiUp)
        {
            tRect.tSize.nX = (GetRectInline().tSize.nY * 4 + 2) / 3;
            nWidth -= tRect.tSize.nX;
        }
        else
        {
            tRect.tSize.nX = nWidth > 4560 ? 4560 : nWidth;
            nWidth -= GetRectInline().tSize.nX;
            tRect.tPosition.nY = nY;
        }
        tRect.tPosition.nX = nX - (int)((float)nWidth * fNewScale * -0.5f);
    }
    else
    {
        fScale = 1.0f;
        tRect.tSize = tScreenSize;
    }
}
