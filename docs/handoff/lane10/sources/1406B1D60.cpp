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
    char _unk0x53[0x05];
    D2UIWidgetStrc** ppChildren;                       // +0x58
    unsigned long long nChildren;                      // +0x60
    unsigned long long nChildRoom;                     // +0x68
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
inline D2UIRectStrc GetRectInlined_1406B1D60(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_1406B1D60
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_1406B1D60(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_1406B1D60(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_1406B1D60& operator+=(const Vector2_1406B1D60& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_1406B1D60& operator*=(const Vector2_1406B1D60& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_1406B1D60& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_1406B1D60 operator+(Vector2_1406B1D60 a, const Vector2_1406B1D60& b) { a += b; return a; }
inline Vector2_1406B1D60 operator*(Vector2_1406B1D60 a, const Vector2_1406B1D60& b) { a *= b; return a; }
inline Vector2_1406B1D60 operator*(Vector2_1406B1D60 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_1406B1D60 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_1406B1D60(pWidget).tPosition;
        const Vector2_1406B1D60 tCorner = Vector2_1406B1D60(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_1406B1D60(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_1406B1D60(tSize) * Vector2_1406B1D60(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_1406B1D60(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

inline Point GetPosition_1406B1D60(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pWidget), &tHome);
}

inline D2UIRectStrc MakeRect_1406B1D60(Point tPlace, D2UIPointStrc tSize)
{
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}

struct Drawn_1406B1D60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Draw();                               // +0x18
    char _unk0x08[0x49];
    bool bShown;                                       // +0x51
};

struct ClipPanel_1406B1D60 : D2UIWidgetStrc
{
    bool bClip;                                        // +0x88

    void DrawChildren();
};

// The part that two rectangles share.
inline D2UIRectStrc GetOverlap_1406B1D60(const D2UIRectStrc& a, const D2UIRectStrc& b)
{
    const int nLeft = a.tPosition.nX >= b.tPosition.nX ? a.tPosition.nX : b.tPosition.nX;
    const int nTop = a.tPosition.nY >= b.tPosition.nY ? a.tPosition.nY : b.tPosition.nY;
    const int nRight = b.tPosition.nX + b.tSize.nX < a.tPosition.nX + a.tSize.nX ? b.tPosition.nX + b.tSize.nX : a.tPosition.nX + a.tSize.nX;
    const int nBottom = b.tPosition.nY + b.tSize.nY < a.tPosition.nY + a.tSize.nY ? b.tPosition.nY + b.tSize.nY : a.tPosition.nY + a.tSize.nY;
    return D2UIRectStrc(nLeft, nTop, nRight - nLeft, nBottom - nTop);
}

// Draws the shown children; a clipping panel leaves out those that lie outside its parent.
// 0x00000001406B1D60
void ClipPanel_1406B1D60::DrawChildren()
{
    const D2UIRectStrc tOuter = MakeRect_1406B1D60(GetPosition_1406B1D60(pParent), pParent->sub_00000001401891A0());
    if (!reinterpret_cast<Drawn_1406B1D60*>(this)->bShown)
        return;
    D2UIWidgetStrc** const ppEnd = ppChildren + nChildren;
    for (D2UIWidgetStrc** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        D2UIWidgetStrc* const pChild = *ppChild;
        if (!reinterpret_cast<Drawn_1406B1D60*>(pChild)->bShown)
            continue;
        if (bClip)
        {
            const D2UIRectStrc tInner = MakeRect_1406B1D60(GetPosition_1406B1D60(pChild), pChild->sub_00000001401891A0());
            const D2UIRectStrc tShared = GetOverlap_1406B1D60(tOuter, tInner);
            if (tShared.tSize.nX <= 0 || tShared.tSize.nY <= 0)
                continue;
        }
        reinterpret_cast<Drawn_1406B1D60*>(pChild)->Draw();
    }
}
