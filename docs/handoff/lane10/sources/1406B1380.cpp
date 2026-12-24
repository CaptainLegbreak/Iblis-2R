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
inline D2UIRectStrc GetRectInlined_140641BC0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140641BC0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140641BC0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140641BC0(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140641BC0& operator+=(const Vector2_140641BC0& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140641BC0& operator*=(const Vector2_140641BC0& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140641BC0& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140641BC0 operator+(Vector2_140641BC0 a, const Vector2_140641BC0& b) { a += b; return a; }
inline Vector2_140641BC0 operator*(Vector2_140641BC0 a, const Vector2_140641BC0& b) { a *= b; return a; }
inline Vector2_140641BC0 operator*(Vector2_140641BC0 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_140641BC0 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140641BC0(pWidget).tPosition;
        const Vector2_140641BC0 tCorner = Vector2_140641BC0(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140641BC0(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140641BC0(tSize) * Vector2_140641BC0(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_140641BC0(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

inline Point GetPosition_140641BC0(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome);
}

// Where a widget is and how big it is, both on the screen.
struct Area_140641BC0
{
    Point tPlace;                                      // +0x00
    D2UIPointStrc tSize;                               // +0x08

    Area_140641BC0(const Point& tPlaceIn, const D2UIPointStrc& tSizeIn) : tPlace(tPlaceIn), tSize(tSizeIn) {}
    int GetRight() const { return tSize.nX + tPlace.x; }
    int GetBottom() const { return tPlace.y + tSize.nY; }
};
inline int GetTop_140641BC0(D2UIWidgetStrc* pWidget)
{
    const Point tPlace = GetPosition_140641BC0(pWidget);
    return tPlace.y;
}

// A container that can scroll: its children, first to last.
struct Container_140641BC0 : D2UIWidgetStrc
{
    char _unk0x088[0x1D0 - 0x84 - 4];
    D2UIWidgetStrc** ppEntries;                        // +0x1D0
    unsigned long long nEntries;                       // +0x1D8

    bool IsClipped(int nSide);
};

// Whether the entries stop short of the container's top (0), bottom (1), left (2) or right (3) edge.
// 0x0000000140641BC0
bool Container_140641BC0::IsClipped(int nSide)
{
    D2UIWidgetStrc** const ppList = ppEntries;
    const Point tFirst = GetPosition_140641BC0(ppList[0]);
    D2UIWidgetStrc* const pLast = ppList[nEntries - 1];
    const Area_140641BC0 tLast(GetPosition_140641BC0(pLast), pLast->sub_0000000140154A90());
    bool bClipped = false;
    switch (nSide)
    {
    case 0:
        bClipped = tFirst.y > GetPosition_140641BC0(this).y;
        break;
    case 1:
        bClipped = tLast.GetBottom() < Area_140641BC0(GetPosition_140641BC0(this), sub_0000000140154A90()).GetBottom();
        break;
    case 2:
        bClipped = tFirst.x > GetPosition_140641BC0(this).x;
        break;
    case 3:
        bClipped = tLast.GetRight() < Area_140641BC0(GetPosition_140641BC0(this), sub_0000000140154A90()).GetRight();
        break;
    }
    return bClipped;
}
