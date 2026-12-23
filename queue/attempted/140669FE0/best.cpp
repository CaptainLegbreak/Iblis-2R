// iblis: std:c++17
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
inline D2UIRectStrc GetRectInlined_140669FE0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140669FE0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140669FE0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140669FE0(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140669FE0& operator+=(const Vector2_140669FE0& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140669FE0& operator*=(const Vector2_140669FE0& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140669FE0& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140669FE0 operator+(Vector2_140669FE0 a, const Vector2_140669FE0& b) { a += b; return a; }
inline Vector2_140669FE0 operator*(Vector2_140669FE0 a, const Vector2_140669FE0& b) { a *= b; return a; }
inline Vector2_140669FE0 operator*(Vector2_140669FE0 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_140669FE0 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140669FE0(pWidget).tPosition;
        const Vector2_140669FE0 tCorner = Vector2_140669FE0(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140669FE0(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140669FE0(tSize) * Vector2_140669FE0(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_140669FE0(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct UI_140669FE0
{
    char _unk0x00[0xB9];
    bool bAlternate;                                   // +0xB9
};
extern UI_140669FE0* g_0000000141EF6910;               // 0x0000000141EF6910
extern float g_0000000141EDE590;                       // 0x0000000141EDE590

struct Panel_140669FE0
{
    char _unk0x000[0xDC8];
    D2UIWidgetStrc* aEntry[8];                         // +0xDC8
    D2UIWidgetStrc* aFallback[8];                      // +0xE08

    D2UIRectStrc GetEntryRect(int nEntry) const;
};

inline bool IsAlternate_140669FE0()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bAlternate;
    return g_0000000141EDE590 > 0.0f;
}

inline bool HasContent_140669FE0(const D2UIWidgetStrc* pEntry)
{
    if (IsAlternate_140669FE0())
        return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(pEntry) + 0x130) != nullptr;
    return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(pEntry) + 0x138) != nullptr;
}

// Where an entry, or its stand-in when it has nothing to show, is on the screen and how big it is there.
// 0x0000000140669FE0
D2UIRectStrc Panel_140669FE0::GetEntryRect(int nEntry) const
{
    D2UIWidgetStrc* pEntry = aEntry[nEntry];
    if (!HasContent_140669FE0(pEntry))
        pEntry = aFallback[nEntry];
    Point tHome;
    const Point tPlace = *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pEntry), &tHome);
    D2UIPointStrc tSize;
    tSize = pEntry->sub_00000001401891A0();
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}
