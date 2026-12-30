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

struct Vector4
{
    float fX, fY, fZ, fW;
    Vector4(float x, float y, float z, float w) : fX(x), fY(y), fZ(z), fW(w) {}
};
struct IntRect
{
    int x, y, w, h;
    IntRect(int nX, int nY, int nW, int nH) : x(nX), y(nY), w(nW), h(nH) {}
};
struct Extents
{
    float f00, f04, f08, f0C, f10, f14;
    Extents() : f00(0.0f), f04(0.0f), f08(0.0f), f0C(0.0f), f10(0.0f), f14(0.0f) {}
};
struct Block60 { float f[6]; };
// How a sprite is drawn.
struct alignas(16) SpriteParams
{
    Vector4 tColor;                         // 0x00
    float f10;                              // 0x10
    int n14;                                // 0x14
    int nFrame;                             // 0x18
    bool b1C;                               // 0x1C
    bool b1D;                               // 0x1D
    bool b1E;                               // 0x1E
    IntRect tClip;                          // 0x20
    Extents t30;                            // 0x30
    float f48, f4C, f50, f54;               // 0x48
    bool b58;                               // 0x58
    float f5C;                              // 0x5C
    Block60 t60;                            // 0x60
    float f78, f7C, f80, f84, f88, f8C, f90, f94, f98, f9C, fA0;
    SpriteParams() : tColor(1.0f, 1.0f, 1.0f, 0.0f), f10(1.0f), n14(0), nFrame(0), b1C(false), b1D(false), b1E(false), tClip(0, 0, 0, 0),
        f48(0.0f), f4C(0.0f), f50(0.0f), f54(0.0f), b58(false), f5C(0.0f), t60(), f78(0.0f), f7C(0.0f), f80(0.0f), f84(0.0f), f88(0.0f), f8C(0.0f),
        f90(0.0f), f94(0.0f), f98(0.0f), f9C(0.0f), fA0(0.0f) {}
};

struct Rect
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C

    Rect() {}
    Rect(Point tPos, D2UIPointStrc tSize) : nX(tPos.x), nY(tPos.y), nWidth(tSize.nX), nHeight(tSize.nY) {}
};
struct Sheet;
struct Cel;
struct CursorSprite
{
    Sheet* pSheet;                          // 0x00
    Cel* pCel;                              // 0x08
};
struct Widget
{
    char unk0x00[0x30];
    Widget* pParent;                        // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0x9C - 0x84];
    Vector4 tColor;                         // 0x9C
    IntRect tMargin;                        // 0xAC
    char unk0xBC[0x190 - 0xBC];
    bool bAlwaysShown;                      // 0x190
    char unk0x191[3];
    int nCount;                             // 0x194
    CursorSprite* pSprite;                  // 0x198
    float fAlpha;                           // 0x1A0
};
struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                       // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
// A colour: blue, green, red and a spare byte.
struct Color_14019BF50
{
    unsigned char nBlue;
    unsigned char nGreen;
    unsigned char nRed;
    unsigned char nSpare;
};
extern const Color_14019BF50 g_0000000141D27238[];   // 0x0000000141D27238

void sub_00000001405F4080(CursorSprite* pSprite, const Point* pPos, SpriteParams* pParams, float fScale);   // 0x00000001405F4080
// iblis: differs the same object under the type this unit uses
void sub_00000001404B8B60(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x00000001404B8B60
void sub_00000001406057B0(Widget* pWidget);   // 0x00000001406057B0

inline float GetScale(Widget* pNode) { return (pNode->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)pNode->pParent) : 1.0f) * pNode->fScale; }

inline bool Enabled()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
inline bool IsValid(const CursorSprite* pSprite)
{
    if (Enabled())
        return pSprite->pSheet != nullptr;
    else
        return pSprite->pCel != nullptr;
}
inline Point GetPosition(Widget* pWidget) { Point tPos; return *PositionPhysical_140C87220(pWidget, &tPos); }
inline void DrawSprite(CursorSprite* pSprite, Widget* pWidget, SpriteParams* pParams, float fScale)
{
    Point tPos;
    sub_00000001405F4080(pSprite, PositionPhysical_140C87220(pWidget, &tPos), pParams, fScale);
}
inline void DrawSprite3(CursorSprite* pSprite, Widget* pWidget, SpriteParams* pParams)
{
    Point tPos;
    const float fParent = pWidget->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)pWidget->pParent) : 1.0f;
    const Point* pPos = PositionPhysical_140C87220(pWidget, &tPos);
    sub_00000001405F4080(pSprite, pPos, pParams, fParent * pWidget->fScale);
}
inline void DrawSprite2(CursorSprite* pSprite, const Point& tPos, SpriteParams* pParams, float fScale)
{
    sub_00000001405F4080(pSprite, &tPos, pParams, fScale);
}
inline Rect GetRectPhysical(Widget* pWidget)
{
    Point tPos;
    const Point tAt = *PositionPhysical_140C87220(pWidget, &tPos);
    return Rect(tAt, ((const D2UIWidgetStrc*)pWidget)->sub_0000000140154A90());
}
inline int GetDrawMode(float fAlpha, int nKind)
{
    switch (nKind)
    {
    case 0:
        if (fAlpha < 0.0f)
            return 5;
        else if (fAlpha < 0.375f)
            return 0;
        else if (fAlpha < 0.625f)
            return 1;
        else if (fAlpha < 0.875f)
            return 2;
        else
            return 5;
    case 1:
        return 3;
    case 2:
        return 4;
    }
    return 5;
}
inline void DrawBox(int nLeft, int nTop, int nRight, int nBottom, unsigned char nColor, int nMode, int nArg)
{
    if (nRight >= nLeft && nBottom >= nTop)
    {
        const unsigned int nAll = *(const unsigned int*)&g_0000000141D27238[nColor];
        sub_00000001404B8B60(nLeft, nTop, nRight, nBottom, (unsigned char)nAll, (unsigned char)(nAll >> 8), g_0000000141D27238[nColor].nRed, nMode, nArg);
    }
}

// Draws the bar: its picture, or a plain box when it has none, then what every widget draws.
// 0x00000001401AFD40
void sub_00000001401AFD40(Widget* pThis)
{
    if (pThis->nCount == 0 && !pThis->bAlwaysShown)
        return;
    CursorSprite* pSprite = pThis->pSprite;
    if (pSprite && IsValid(pSprite))
    {
        SpriteParams tParams;
        tParams.tColor = pThis->tColor;
        tParams.f10 = pThis->fAlpha;
        tParams.tClip = pThis->tMargin;
        const int nMargin = pThis->tMargin.w;
        tParams.tClip.x += nMargin;
        tParams.tClip.w = GetRectPhysical(pThis).nWidth - nMargin;
        DrawSprite3(pSprite, pThis, &tParams);
    }
    else
    {
        Rect tRect = GetRectPhysical(pThis);
        tRect.nX += pThis->tMargin.w;
        tRect.nWidth -= pThis->tMargin.w;
        const int nMode = GetDrawMode(pThis->fAlpha, 0);
        DrawBox(tRect.nX, tRect.nY, tRect.nX + tRect.nWidth, tRect.nY + tRect.nHeight, 0, nMode, 1);
    }
    sub_00000001406057B0(pThis);
}
