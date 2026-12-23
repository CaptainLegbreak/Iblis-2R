#include <math.h>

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
    char _unk0x38[0x10];
    float fAnchorX;                                    // +0x48
    float fAnchorY;                                    // +0x4C
    char _unk0x50[0x02];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;
    D2UIPointStrc sub_00000001401891A0() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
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
}

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_14021E640(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_14021E640
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_14021E640(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_14021E640(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_14021E640& operator+=(const Vector2_14021E640& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_14021E640& operator*=(const Vector2_14021E640& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_14021E640& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_14021E640 operator+(Vector2_14021E640 a, const Vector2_14021E640& b) { a += b; return a; }
inline Vector2_14021E640 operator*(Vector2_14021E640 a, const Vector2_14021E640& b) { a *= b; return a; }
inline Vector2_14021E640 operator*(Vector2_14021E640 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_14021E640 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_14021E640(pWidget).tPosition;
        const Vector2_14021E640 tCorner = Vector2_14021E640(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_14021E640(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_14021E640(tSize) * Vector2_14021E640(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
        }
        pWidget = pOuter;
    }
    Point tPoint;
    tPoint.x = static_cast<int>(roundf(tAt.fX));
    tPoint.y = static_cast<int>(roundf(tAt.fY));
    *pOut = tPoint;
    return pOut;
}

struct sub_0000000140189160_Node
{
    char unk0x00[0x30];
    sub_0000000140189160_Node* pParent;                // +0x30
    char unk0x38[0x48];
    float fScale;                                      // +0x80
};

// The verified total scale, kept in this unit: a widget's own scale times its parents'.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* p)
{
    return (p->pParent ? sub_0000000140189160(p->pParent) : 1.0f) * p->fScale;
}

// The verified on-screen size getter, kept in this unit.
// 0x00000001401891A0
__declspec(noinline) D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0() const
{
    const D2UIWidgetStrc* p = this;
    const float fTotal = (p->pParent ? sub_0000000140189160(reinterpret_cast<sub_0000000140189160_Node*>(p->pParent)) : 1.0f) * p->fScale;
    const D2UIRectStrc tWidgetRect = GetRectInlined_14021E640(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

extern const unsigned char g_0000000141D705D0[];           // 0x0000000141D705D0
// A color: blue, green, red and a spare byte.
struct Color_1401DE7F0
{
    unsigned char nBlue;                               // +0x00
    unsigned char nGreen;                              // +0x01
    unsigned char nRed;                                // +0x02
    unsigned char nSpare;                              // +0x03
};
extern const Color_1401DE7F0 g_0000000141E164B8[];     // 0x0000000141E164B8
void sub_0000000140527430(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x0000000140527430

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_14021E640(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    const Point tPlace = *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pWidget), &tHome);
    D2UIPointStrc tSize;
    tSize = pWidget->sub_00000001401891A0();
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}

inline unsigned char GetColor_14021E640(int nKind)
{
    return static_cast<unsigned int>(nKind) <= 4 ? g_0000000141D705D0[nKind] : 0;
}

inline void DrawFrame_14021E640(D2UIRectStrc tRect, unsigned char nColor)
{
    const int nX1 = tRect.tPosition.nX;
    const int nY1 = tRect.tPosition.nY;
    const int nX2 = tRect.tSize.nX + tRect.tPosition.nX;
    const int nY2 = tRect.tSize.nY + tRect.tPosition.nY;
    if (nX2 < nX1 || nY2 < nY1)
        return;
    const Color_1401DE7F0 tColor = g_0000000141E164B8[nColor];
    sub_0000000140527430(nX1, nY1, nX2, nY2, tColor.nBlue, tColor.nGreen, tColor.nRed, 0, 1);
}

// Draws a frame around the widget in the color of its kind.
// 0x000000014021E640
void sub_000000014021E640(D2UIWidgetStrc* pWidget, int nKind)
{
    const D2UIRectStrc tShown = GetScreenRect_14021E640(pWidget);
    const unsigned char nColor = GetColor_14021E640(nKind);
    DrawFrame_14021E640(tShown, nColor);
}
