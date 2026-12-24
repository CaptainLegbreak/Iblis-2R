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
inline D2UIRectStrc GetRectInlined_140658780(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140658780
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140658780(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140658780(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140658780& operator+=(const Vector2_140658780& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140658780& operator*=(const Vector2_140658780& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140658780& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140658780 operator+(Vector2_140658780 a, const Vector2_140658780& b) { a += b; return a; }
inline Vector2_140658780 operator*(Vector2_140658780 a, const Vector2_140658780& b) { a *= b; return a; }
inline Vector2_140658780 operator*(Vector2_140658780 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_140658780 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140658780(pWidget).tPosition;
        const Vector2_140658780 tCorner = Vector2_140658780(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140658780(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140658780(tSize) * Vector2_140658780(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_140658780(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

inline Point GetPosition_140658780(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget), &tHome);
}

inline D2UIRectStrc MakeRect_140658780(const Point& tPlace, const D2UIPointStrc& tSize)
{
    D2UIRectStrc tRect;
    tRect.tPosition = D2UIPointStrc(tPlace.x, tPlace.y);
    tRect.tSize = tSize;
    return tRect;
}

struct Panel_140658780 : D2UIWidgetStrc
{
    char _unk0x084[0x5C8 - 0x88];
    D2UIWidgetStrc tInner;                             // +0x5C8

    D2UIRectStrc GetScreenRect();
};

// The rectangle on the screen that holds both the panel and the widget inside it.
// 0x0000000140658780
D2UIRectStrc Panel_140658780::GetScreenRect()
{
    Point tHome;
    const Point tPlaceA = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(&tInner), &tHome);
    const D2UIRectStrc a = MakeRect_140658780(tPlaceA, tInner.sub_0000000140154A90());
    const Point tPlaceB = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(static_cast<D2UIWidgetStrc*>(this)), &tHome);
    const D2UIRectStrc b = MakeRect_140658780(tPlaceB, sub_0000000140154A90());
    long long nLeft = a.tPosition.nX < b.tPosition.nX ? a.tPosition.nX : b.tPosition.nX;
    const int nTop = a.tPosition.nY < b.tPosition.nY ? a.tPosition.nY : b.tPosition.nY;
    long long nRight = b.tPosition.nX + b.tSize.nX < a.tPosition.nX + a.tSize.nX ? a.tPosition.nX + a.tSize.nX : b.tPosition.nX + b.tSize.nX;
    const int nBottom = b.tPosition.nY + b.tSize.nY < a.tPosition.nY + a.tSize.nY ? a.tPosition.nY + a.tSize.nY : b.tPosition.nY + b.tSize.nY;
    return D2UIRectStrc(nLeft, nTop, nRight - nLeft, nBottom - nTop);
}
