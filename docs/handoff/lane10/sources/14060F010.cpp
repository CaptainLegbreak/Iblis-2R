#include <new>
namespace
{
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

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    char _unk0x80[0x10];
    D2UIWidgetStrc* pContent;                          // +0x90
    char _unk0x98[0x6C];
    int nDirection;                                    // +0x104

    D2UIRectStrc GetRect() const;
    D2UIRectStrc sub_00000001405F8050() const;         // 0x00000001405F8050
    float sub_000000014060F010() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x00000001405F8000
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

inline D2UIRectStrc GetRectInlined_14060F010(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return pWidget->pParent->GetRect();
    return pWidget->tRect;
}

// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_14060F010(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}

// How far the content is scrolled, from 0 to 1.
// 0x000000014060F010
float D2UIWidgetStrc::sub_000000014060F010() const
{
    const int nDir = nDirection;
    const D2UIRectStrc tContent = pContent->sub_00000001405F8050();
    const D2UIPointStrc tViewSize = GetRectInlined_14060F010(this).tSize;
    int nPosition;
    int nRange;
    if (nDir == 1)
    {
        if (tContent.tSize.nX <= tViewSize.nX)
            return 0.0f;
        nPosition = -GetPlace_14060F010(pContent).tPosition.nX;
        nRange = tContent.tSize.nX - tViewSize.nX;
    }
    else
    {
        if (tContent.tSize.nY <= tViewSize.nY)
            return 0.0f;
        nPosition = -GetPlace_14060F010(pContent).tPosition.nY;
        nRange = tContent.tSize.nY - tViewSize.nY;
    }
    return static_cast<float>(nPosition) / static_cast<float>(nRange);
}
