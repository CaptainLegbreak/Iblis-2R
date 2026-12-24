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
    D2UIPointStrc sub_0000000140154A90() const;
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

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_140646AC0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140646AC0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140646AC0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140646AC0(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140646AC0& operator+=(const Vector2_140646AC0& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140646AC0& operator*=(const Vector2_140646AC0& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140646AC0& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140646AC0 operator+(Vector2_140646AC0 a, const Vector2_140646AC0& b) { a += b; return a; }
inline Vector2_140646AC0 operator*(Vector2_140646AC0 a, const Vector2_140646AC0& b) { a *= b; return a; }
inline Vector2_140646AC0 operator*(Vector2_140646AC0 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_140646AC0 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140646AC0(pWidget).tPosition;
        const Vector2_140646AC0 tCorner = Vector2_140646AC0(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140646AC0(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140646AC0(tSize) * Vector2_140646AC0(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
        }
        pWidget = pOuter;
    }
    Point tPoint;
    tPoint.x = static_cast<int>(roundf(tAt.fX));
    tPoint.y = static_cast<int>(roundf(tAt.fY));
    *pOut = tPoint;
    return pOut;
}

struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];
    sub_0000000140154A50_Node* pParent;                // +0x30
    char unk0x38[0x48];
    float fScale;                                      // +0x80
};

// The verified total scale, kept in this unit: a widget's own scale times its parents'.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* p)
{
    return (p->pParent ? sub_0000000140154A50(p->pParent) : 1.0f) * p->fScale;
}

// The verified on-screen size getter, kept in this unit.
// 0x0000000140154A90
__declspec(noinline) D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90() const
{
    const D2UIWidgetStrc* p = this;
    const float fTotal = (p->pParent ? sub_0000000140154A50(reinterpret_cast<sub_0000000140154A50_Node*>(p->pParent)) : 1.0f) * p->fScale;
    const D2UIRectStrc tWidgetRect = GetRectInlined_140646AC0(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

inline Point GetPosition_140646AC0(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome);
}

inline D2UIRectStrc MakeRect_140646AC0(Point tPlace, D2UIPointStrc tSize)
{
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}

inline int Clamp_140646AC0(int nValue, int nLow, int nHigh)
{
    return nValue < nLow ? nLow : (nHigh < nValue ? nHigh : nValue);
}

// A scroll bar: its thumb, and whether it runs across.
struct ScrollBar_140646AC0 : D2UIWidgetStrc
{
    char _unk0x084[0x580 - 0x88];
    D2UIWidgetStrc* pThumb;                            // +0x580
    bool bAcross;                                      // +0x588

    float GetRatio(Point tCursor);
};

// Where the cursor puts the thumb along the bar, from 0 to 1: the thumb centred on the cursor, kept inside the bar.
// 0x0000000140646AC0
float ScrollBar_140646AC0::GetRatio(Point tCursor)
{
    Point tHome;
    const Point tPlace = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(this), &tHome);
    D2UIPointStrc tSize;
    tSize = sub_0000000140154A90();
    const D2UIPointStrc tThumb = pThumb->sub_0000000140154A90();
    int nMaxX = tSize.nX + tPlace.x;
    nMaxX -= tThumb.nX;
    int nMaxY = tSize.nY + tPlace.y;
    nMaxY -= tThumb.nY;
    if (bAcross)
    {
        const int nX = Clamp_140646AC0(tCursor.x - tThumb.nX / 2, tPlace.x, nMaxX);
        return static_cast<float>(nX - tPlace.x) / static_cast<float>(nMaxX - tPlace.x);
    }
    const int nY = Clamp_140646AC0(tCursor.y - tThumb.nY / 2, tPlace.y, nMaxY);
    return static_cast<float>(nY - tPlace.y) / static_cast<float>(nMaxY - tPlace.y);
}
