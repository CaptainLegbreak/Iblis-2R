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
inline D2UIRectStrc GetRectInlined_1405FA6A0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_1405FA6A0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_1405FA6A0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_1405FA6A0(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_1405FA6A0& operator+=(const Vector2_1405FA6A0& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_1405FA6A0& operator*=(const Vector2_1405FA6A0& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_1405FA6A0& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_1405FA6A0 operator+(Vector2_1405FA6A0 a, const Vector2_1405FA6A0& b) { a += b; return a; }
inline Vector2_1405FA6A0 operator*(Vector2_1405FA6A0 a, const Vector2_1405FA6A0& b) { a *= b; return a; }
inline Vector2_1405FA6A0 operator*(Vector2_1405FA6A0 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_1405FA6A0 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_1405FA6A0(pWidget).tPosition;
        const Vector2_1405FA6A0 tCorner = Vector2_1405FA6A0(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_1405FA6A0(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_1405FA6A0(tSize) * Vector2_1405FA6A0(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_1405FA6A0(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct UI_1405FA6A0
{
    char _unk0x00[0xB9];
    bool bAlternate;                                   // +0xB9
};
extern UI_1405FA6A0* g_0000000141E076A8;               // 0x0000000141E076A8
// iblis: differs the same object, under the type this unit uses
extern float g_0000000141DEF328;                       // 0x0000000141DEF328

struct Panel_1405FA6A0
{
    char _unk0x000[0xDC8];
    D2UIWidgetStrc* aEntry[8];                         // +0xDC8
    D2UIWidgetStrc* aFallback[8];                      // +0xE08

    D2UIRectStrc GetEntryRect(int nEntry) const;
};

inline bool IsAlternate_1405FA6A0()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bAlternate;
    return g_0000000141DEF328 > 0.0f;
}

inline bool HasContent_1405FA6A0(const D2UIWidgetStrc* pEntry)
{
    if (IsAlternate_1405FA6A0())
        return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(pEntry) + 0x130) != nullptr;
    return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(pEntry) + 0x138) != nullptr;
}

// Where an entry, or its stand-in when it has nothing to show, is on the screen and how big it is there.
// 0x00000001405FA6A0
D2UIRectStrc Panel_1405FA6A0::GetEntryRect(int nEntry) const
{
    D2UIWidgetStrc* pEntry = aEntry[nEntry];
    if (!HasContent_1405FA6A0(pEntry))
        pEntry = aFallback[nEntry];
    Point tHome;
    const Point tPlace = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pEntry), &tHome);
    D2UIPointStrc tSize;
    tSize = pEntry->sub_0000000140154A90();
    D2UIRectStrc tRect;
    tRect.tPosition.nX = tPlace.x;
    tRect.tPosition.nY = tPlace.y;
    tRect.tSize.nX = tSize.nX;
    tRect.tSize.nY = tSize.nY;
    return tRect;
}
