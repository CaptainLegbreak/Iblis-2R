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
inline D2UIRectStrc GetRectInlined_1401DDE00(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_1401DDE00
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_1401DDE00(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_1401DDE00(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_1401DDE00& operator+=(const Vector2_1401DDE00& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_1401DDE00& operator*=(const Vector2_1401DDE00& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_1401DDE00& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_1401DDE00 operator+(Vector2_1401DDE00 a, const Vector2_1401DDE00& b) { a += b; return a; }
inline Vector2_1401DDE00 operator*(Vector2_1401DDE00 a, const Vector2_1401DDE00& b) { a *= b; return a; }
inline Vector2_1401DDE00 operator*(Vector2_1401DDE00 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_1401DDE00 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_1401DDE00(pWidget).tPosition;
        const Vector2_1401DDE00 tCorner = Vector2_1401DDE00(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_1401DDE00(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_1401DDE00(tSize) * Vector2_1401DDE00(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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

struct sub_00000001401F2EB0_Object;
int sub_00000001401DAE80(sub_00000001401F2EB0_Object* pObj);   // 0x00000001401DAE80
struct Grid_1401DDE00;
D2UIRectStrc* sub_00000001401F3DB0(Grid_1401DDE00* pGrid, D2UIRectStrc* pRect, D2UIPointStrc tCells);   // 0x00000001401F3DB0
Point* sub_00000001401DAF20(Grid_1401DDE00* pGrid, Point* pPoint, void* pItem);   // 0x00000001401DAF20

inline float GetTotalScale_1401DDE00(D2UIWidgetStrc* pWidget)
{
    return (pWidget->pParent ? sub_0000000140189160(reinterpret_cast<sub_0000000140189160_Node*>(pWidget->pParent)) : 1.0f) * pWidget->fScale;
}

inline D2UIPointStrc ToPoint_1401DDE00(const Vector2_1401DDE00& t)
{
    const int nX = static_cast<int>(t.fX);
    const int nY = static_cast<int>(t.fY);
    return D2UIPointStrc(nX, nY);
}

struct Grid_1401DDE00 : D2UIWidgetStrc
{
    char _unk0x084[0x630 - 0x88];
    D2UIPointStrc tOffset;                             // +0x630

    D2UIRectStrc GetPlacedRect(D2UIPointStrc tCells, void* pItem);
};

// Where the grid's block for an item is on the screen: at the item's cell, moved by the grid's offset and its place,
// and up by the bar above it. sub_0000000140189160
// 0x00000001401DDE00
D2UIRectStrc Grid_1401DDE00::GetPlacedRect(D2UIPointStrc tCells, void* pItem)
{
    D2UIRectStrc tHomeRect;
    const D2UIRectStrc* const pCentered = sub_00000001401F3DB0(this, &tHomeRect, tCells);
    const int nWide = pCentered->tSize.nX;
    const int nHigh = pCentered->tSize.nY;
    const float fTotal = GetTotalScale_1401DDE00(this);
    const D2UIPointStrc tMoved = ToPoint_1401DDE00(Vector2_1401DDE00(tOffset) * fTotal);
    for (int nOnce = 1; nOnce; --nOnce)
    {
    }
    Point tHomeCell;
    const Point* const pCell = sub_00000001401DAF20(this, &tHomeCell, pItem);
    Point tHome;
    const Point* const pPlace = PositionPhysical_140D096B0(reinterpret_cast<Widget*>(static_cast<D2UIWidgetStrc*>(this)), &tHome);
    const D2UIPointStrc tSum(pCell->x + pPlace->x, pCell->y + pPlace->y);
    D2UIPointStrc tAt = tMoved;
    tAt.nX += tSum.nX;
    tAt.nY += tSum.nY;
    const int nX = tAt.nX;
    int nY = tAt.nY;
    nY -= sub_00000001401DAE80(reinterpret_cast<sub_00000001401F2EB0_Object*>(this));
    return D2UIRectStrc(nX, nY, nWide, nHigh);
 }
