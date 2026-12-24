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
inline D2UIRectStrc GetRectInlined_140498430(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_140498430
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_140498430(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_140498430(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_140498430& operator+=(const Vector2_140498430& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_140498430& operator*=(const Vector2_140498430& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_140498430& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_140498430 operator+(Vector2_140498430 a, const Vector2_140498430& b) { a += b; return a; }
inline Vector2_140498430 operator*(Vector2_140498430 a, const Vector2_140498430& b) { a *= b; return a; }
inline Vector2_140498430 operator*(Vector2_140498430 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x00000001405F8380
static __declspec(noinline) Point* PositionPhysical_140C87220(Widget* pStart, Point* pOut)
{
    Vector2_140498430 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_140498430(pWidget).tPosition;
        const Vector2_140498430 tCorner = Vector2_140498430(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_140498430(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_140498430(tSize) * Vector2_140498430(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_140498430(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct Object_00000001405F7C10;
struct Entry_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
struct Widget_140605C10;
void sub_0000000140605C10(Widget_140605C10* pWidget);  // 0x0000000140605C10
int sub_00000001400609B0();                            // 0x00000001400609B0
int sub_0000000140060A40();                            // 0x0000000140060A40
struct Color_140605C10
{
    float r;                                           // +0x00
    float g;                                           // +0x04
    float b;                                           // +0x08
    float a;                                           // +0x0C

    Color_140605C10(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};
void sub_00000001404B8E00(int nX, int nY, int nWidth, int nHeight, const Color_140605C10* pColor);   // 0x00000001404B8E00

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_140498430(D2UIWidgetStrc* pWidget)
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

inline void FillBand_140498430(int nLeft, int nTop, int nRight, int nBottom, const Color_140605C10& tColor)
{
    sub_00000001404B8E00(nLeft, nTop, nRight, nBottom, &tColor);
}

// Fills everything on the screen outside the rectangle.
inline void DimAround_140498430(const D2UIRectStrc& tClear, float fAlpha)
{
    const Color_140605C10 tColor(0.0f, 0.0f, 0.0f, fAlpha);
    FillBand_140498430(0, 0, sub_00000001400609B0(), tClear.tPosition.nY, tColor);
    FillBand_140498430(0, tClear.tPosition.nY, tClear.tPosition.nX, tClear.tPosition.nY + tClear.tSize.nY, tColor);
    FillBand_140498430(tClear.tPosition.nX + tClear.tSize.nX, tClear.tPosition.nY, sub_00000001400609B0(), tClear.tPosition.nY + tClear.tSize.nY, tColor);
    FillBand_140498430(0, tClear.tPosition.nY + tClear.tSize.nY, sub_00000001400609B0(), sub_0000000140060A40(), tColor);
}

struct Page_140498430
{
    char _unk0x00[0xA0];
    D2UIRectStrc tBackground;                          // +0xA0
    char _unk0xB0[0x08];
};

struct Panel_140498430 : D2UIWidgetStrc
{
    char _unk0x088[0x1B4 - 0x88];
    int nPage;                                         // +0x01B4
    char _unk0x1B8[0x25A8 - 0x1B8];
    Page_140498430* pPages;                            // +0x25A8

    void Draw();
};

struct Side_140498430
{
    int nLength;                                       // +0x00
};

inline void SetRect_140498430(D2UIWidgetStrc* pWidget, const D2UIRectStrc& t)
{
    const int nX = t.tPosition.nX;
    const int nY = t.tPosition.nY;
    pWidget->tRect.tPosition.nX = nX;
    pWidget->tRect.tPosition.nY = nY;
    Side_140498430 tWide;
    tWide.nLength = t.tSize.nX;
    pWidget->tRect.tSize.nY = t.tSize.nY;
    pWidget->tRect.tSize.nX = tWide.nLength;
}

// Puts the background where the current page wants it, dims the screen around it and draws as the base widget does.
// 0x0000000140498430
void Panel_140498430::Draw()
{
    if (D2UIWidgetStrc* const pBackground = reinterpret_cast<D2UIWidgetStrc*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(this), "background")))
    {
        if (pPages)
        {
            const Page_140498430& tPage = pPages[nPage];
            SetRect_140498430(pBackground, tPage.tBackground);
            DimAround_140498430(GetScreenRect_140498430(pBackground), 0.8f);
        }
    }
    sub_0000000140605C10(reinterpret_cast<Widget_140605C10*>(this));
}
