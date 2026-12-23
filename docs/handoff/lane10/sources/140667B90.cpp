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
    D2UIRectStrc tMargin;                              // +0x38
    float fAnchorX;                                    // +0x48
    float fAnchorY;                                    // +0x4C
    char _unk0x50[0x02];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80
    bool Contains(D2UIPointStrc tPoint);

    D2UIRectStrc GetRect() const;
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
inline D2UIRectStrc GetRectInlined_140667B90(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140667B90
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140667B90(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140667B90(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140667B90& operator+=(const Vector2_140667B90& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140667B90& operator*=(const Vector2_140667B90& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140667B90& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140667B90 operator+(Vector2_140667B90 a, const Vector2_140667B90& b) { a += b; return a; }
inline Vector2_140667B90 operator*(Vector2_140667B90 a, const Vector2_140667B90& b) { a *= b; return a; }
inline Vector2_140667B90 operator*(Vector2_140667B90 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_140667B90 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140667B90(pWidget).tPosition;
        const Vector2_140667B90 tCorner = Vector2_140667B90(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140667B90(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140667B90(tSize) * Vector2_140667B90(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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

inline void Scale_140667B90(D2UIRectStrc& tArea, float f)
{
    tArea.tPosition.nX = static_cast<int>(static_cast<float>(tArea.tPosition.nX) * f);
    tArea.tPosition.nY = static_cast<int>(static_cast<float>(tArea.tPosition.nY) * f);
    tArea.tSize.nX = static_cast<int>(static_cast<float>(tArea.tSize.nX) * f);
    tArea.tSize.nY = static_cast<int>(static_cast<float>(tArea.tSize.nY) * f);
}

// Whether a screen point falls inside the widget's rectangle grown by its margins, scaled by the parents' scales and
// the widget's own, at its on-screen position.
// 0x0000000140667B90
bool D2UIWidgetStrc::Contains(D2UIPointStrc tPoint)
{
    D2UIWidgetStrc* const pOuter = pParent;
    const D2UIRectStrc tRectNow = GetRectInlined_140667B90(this);
    const int nMarginX = tMargin.tPosition.nX;
    const int nMarginY = tMargin.tPosition.nY;
    D2UIRectStrc tScaled(-nMarginX, -nMarginY, nMarginX + tMargin.tSize.nX + tRectNow.tSize.nX, nMarginY + tMargin.tSize.nY + tRectNow.tSize.nY);
    const float fTotal = (pOuter ? sub_0000000140189160(reinterpret_cast<sub_0000000140189160_Node*>(pOuter)) : 1.0f) * fScale;
    Scale_140667B90(tScaled, fTotal);
    for (int nOnce = 1; nOnce; --nOnce)
    {
    }
    Point tHome;
    const Point* pPosition = PositionPhysical_140D096B0(reinterpret_cast<Widget*>(this), &tHome);
    tScaled.tPosition.nX += pPosition->x;
    tScaled.tPosition.nY += pPosition->y;
    return tPoint.nX >= tScaled.tPosition.nX && tPoint.nY >= tScaled.tPosition.nY && tPoint.nX < tScaled.tPosition.nX + tScaled.tSize.nX && tPoint.nY < tScaled.tPosition.nY + tScaled.tSize.nY;
}
