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
inline D2UIRectStrc GetRectInlined_140222270(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140222270
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140222270(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140222270(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140222270& operator+=(const Vector2_140222270& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140222270& operator*=(const Vector2_140222270& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140222270& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140222270 operator+(Vector2_140222270 a, const Vector2_140222270& b) { a += b; return a; }
inline Vector2_140222270 operator*(Vector2_140222270 a, const Vector2_140222270& b) { a *= b; return a; }
inline Vector2_140222270 operator*(Vector2_140222270 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_140222270 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140222270(pWidget).tPosition;
        const Vector2_140222270 tCorner = Vector2_140222270(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140222270(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140222270(tSize) * Vector2_140222270(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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

struct Grid_140222270;
D2UIRectStrc* sub_00000001401F3DB0(Grid_140222270* pGrid, D2UIRectStrc* pRect, D2UIPointStrc tCells);   // 0x00000001401F3DB0

struct Grid_140222270 : D2UIWidgetStrc
{
    char _unk0x084[0x5B8 - 0x88];
    D2UIPointStrc tCell;                               // +0x5B8

    D2UIRectStrc GetBlockRect(D2UIPointStrc tCells, D2UIPointStrc tAt);
};

inline float GetTotalScale_140222270(D2UIWidgetStrc* pWidget)
{
    return (pWidget->pParent ? sub_0000000140189160(reinterpret_cast<sub_0000000140189160_Node*>(pWidget->pParent)) : 1.0f) * pWidget->fScale;
}

inline D2UIPointStrc ToPoint_140222270(const Vector2_140222270& t)
{
    const int nX = static_cast<int>(roundf(t.fX));
    const int nY = static_cast<int>(roundf(t.fY));
    return D2UIPointStrc(nX, nY);
}

// Where a block of so many cells is when it starts at the given cell.
// 0x0000000140222270
D2UIRectStrc Grid_140222270::GetBlockRect(D2UIPointStrc tCells, D2UIPointStrc tAt)
{
    const int nAtX = tAt.nX;
    D2UIRectStrc tHomeRect;
    const D2UIRectStrc* const pCentered = sub_00000001401F3DB0(this, &tHomeRect, tCells);
    const int nWide = pCentered->tSize.nX;
    const int nHigh = pCentered->tSize.nY;
    const Vector2_140222270 tMany(D2UIPointStrc(nAtX, tAt.nY));
    const Vector2_140222270 tOne(tCell);
    const D2UIPointStrc tMoved = ToPoint_140222270(tOne * GetTotalScale_140222270(this) * tMany);
    const Point* const pPlace = PositionPhysical_140D096B0(reinterpret_cast<Widget*>(static_cast<D2UIWidgetStrc*>(this)), reinterpret_cast<Point*>(&tAt));
    D2UIRectStrc tRect;
    tRect.tSize.nX = nWide;
    tRect.tPosition.nX = pPlace->x + tMoved.nX;
    tRect.tPosition.nY = pPlace->y + tMoved.nY;
    tRect.tSize.nY = nHigh;
    return tRect;
}
