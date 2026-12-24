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
inline D2UIRectStrc GetRectInlined_14019A090(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_14019A090
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_14019A090(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_14019A090(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_14019A090& operator+=(const Vector2_14019A090& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_14019A090& operator*=(const Vector2_14019A090& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_14019A090& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_14019A090 operator+(Vector2_14019A090 a, const Vector2_14019A090& b) { a += b; return a; }
inline Vector2_14019A090 operator*(Vector2_14019A090 a, const Vector2_14019A090& b) { a *= b; return a; }
inline Vector2_14019A090 operator*(Vector2_14019A090 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_14019A090 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_14019A090(pWidget).tPosition;
        const Vector2_14019A090 tCorner = Vector2_14019A090(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_14019A090(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_14019A090(tSize) * Vector2_14019A090(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_14019A090(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct Widget_140198390;
int sub_0000000140198390(Widget_140198390* pWidget);   // 0x0000000140198390
struct sub_00000001401B0790_Object;
int sub_0000000140198410(sub_00000001401B0790_Object* pObj);   // 0x0000000140198410

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_14019A090(D2UIWidgetStrc* pWidget)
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

inline bool IsInside_14019A090(D2UIRectStrc tRect, Point tPoint)
{
    return tPoint.x >= tRect.tPosition.nX && tPoint.y >= tRect.tPosition.nY
        && tPoint.x < tRect.tSize.nX + tRect.tPosition.nX && tPoint.y < tRect.tSize.nY + tRect.tPosition.nY;
}

// Whether a point on the screen is inside the panel or the two bars above it.
// 0x000000014019A090
bool sub_000000014019A090(D2UIWidgetStrc* pPanel, Point tPoint)
{
    D2UIRectStrc tShown = GetScreenRect_14019A090(pPanel);
    const int nBars = sub_0000000140198390(reinterpret_cast<Widget_140198390*>(pPanel)) + sub_0000000140198410(reinterpret_cast<sub_00000001401B0790_Object*>(pPanel));
    tShown.tPosition.nY -= nBars;
    tShown.tSize.nY += nBars;
    return IsInside_14019A090(tShown, tPoint);
}
