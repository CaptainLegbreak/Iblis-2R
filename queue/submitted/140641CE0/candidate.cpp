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
inline D2UIRectStrc GetRectInlined_140641CE0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140641CE0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140641CE0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140641CE0(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140641CE0& operator+=(const Vector2_140641CE0& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140641CE0& operator*=(const Vector2_140641CE0& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140641CE0& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140641CE0 operator+(Vector2_140641CE0 a, const Vector2_140641CE0& b) { a += b; return a; }
inline Vector2_140641CE0 operator*(Vector2_140641CE0 a, const Vector2_140641CE0& b) { a *= b; return a; }
inline Vector2_140641CE0 operator*(Vector2_140641CE0 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_140641CE0 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140641CE0(pWidget).tPosition;
        const Vector2_140641CE0 tCorner = Vector2_140641CE0(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140641CE0(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140641CE0(tSize) * Vector2_140641CE0(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_140641CE0(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct List_140641CE0;
bool sub_0000000140641BC0(List_140641CE0* pList, int nSide);   // 0x0000000140641BC0
bool sub_0000000140641870(List_140641CE0* pList, int nSide);   // 0x0000000140641870

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_140641CE0(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    const Point tPlace = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome);
    D2UIPointStrc tSize;
    tSize = pWidget->sub_0000000140154A90();
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}

struct List_140641CE0 : D2UIWidgetStrc
{
    char _unk0x084[0xE0 - 0x88];
    int nDirection;                                    // +0x0E0
    char _unk0x0E4[0x1D0 - 0xE4];
    D2UIWidgetStrc** ppEntries;                        // +0x1D0
    unsigned long long nEntries;                       // +0x1D8

    void Recycle(int nSide);
};

inline Point GetPosition_140641CE0(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome);
}

inline int GetX_140641CE0(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome)->x;
}

inline int Abs_140641CE0(int n) { return n < 0 ? -n : n; }

// Takes entries from one end of the endless list to the other for as long as that side has room, then once more at
// whichever end has the smaller gap.
// 0x0000000140641CE0
void List_140641CE0::Recycle(int nSide)
{
    int nFrom = nSide;
    while (sub_0000000140641BC0(this, nFrom))
    {
        if (!sub_0000000140641870(this, nFrom))
            break;
    }

    D2UIWidgetStrc** const ppList = ppEntries;
    const Point tFirst = GetPosition_140641CE0(ppList[0]);
    const D2UIRectStrc tLast2 = GetScreenRect_140641CE0(ppList[nEntries - 1]);
    const D2UIRectStrc tLast = tLast2;
    const D2UIRectStrc& tLastCopy = tLast;
    const int nWay = nDirection;
    int nBefore;
    int nAfter;
    if (nWay == 2)
    {
        nBefore = tFirst.y - GetPosition_140641CE0(this).y;
        const D2UIRectStrc tShown = GetScreenRect_140641CE0(this);
        nAfter = tShown.tSize.nY + tShown.tPosition.nY - tLast.tSize.nY - tLastCopy.tPosition.nY;
    }
    else
    {
        nBefore = tFirst.x - GetPosition_140641CE0(this).x;
        nAfter = GetX_140641CE0(this) - tLast.tSize.nX - tLastCopy.tPosition.nX + sub_0000000140154A90().nX;
    }
    if (Abs_140641CE0(nAfter) < Abs_140641CE0(nBefore))
        sub_0000000140641870(this, nWay == 2 ? 1 : 3);
    else
        sub_0000000140641870(this, nWay == 2 ? 0 : 2);
}
