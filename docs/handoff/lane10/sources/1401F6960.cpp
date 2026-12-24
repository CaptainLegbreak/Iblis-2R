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
inline D2UIRectStrc GetRectInlined_1401F6960(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget;

struct Vector2_1401F6960
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Vector2_1401F6960(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
    explicit Vector2_1401F6960(const D2UIPointStrc& t)
        : fX(static_cast<float>(t.nX)), fY(static_cast<float>(t.nY))
    {
    }
    Vector2_1401F6960& operator+=(const Vector2_1401F6960& t) { fX += t.fX; fY += t.fY; return *this; }
    Vector2_1401F6960& operator*=(const Vector2_1401F6960& t) { fX *= t.fX; fY *= t.fY; return *this; }
    Vector2_1401F6960& operator*=(float f) { fX *= f; fY *= f; return *this; }
};
inline Vector2_1401F6960 operator+(Vector2_1401F6960 a, const Vector2_1401F6960& b) { a += b; return a; }
inline Vector2_1401F6960 operator*(Vector2_1401F6960 a, const Vector2_1401F6960& b) { a *= b; return a; }
inline Vector2_1401F6960 operator*(Vector2_1401F6960 a, float b) { a *= b; return a; }

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};

// The verified position getter, kept in this unit like GetRect.
// 0x0000000140667CC0
static __declspec(noinline) Point* PositionPhysical_140D096B0(Widget* pStart, Point* pOut)
{
    Vector2_1401F6960 tAt(0.0f, 0.0f);
    D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pStart);
    while (pWidget)
    {
        D2UIWidgetStrc* const pOuter = pWidget->pParent;
        const D2UIPointStrc tPlace = GetRectInlined_1401F6960(pWidget).tPosition;
        const Vector2_1401F6960 tCorner = Vector2_1401F6960(tPlace) + tAt;
        tAt = tCorner;
        if (pOuter)
        {
            const D2UIPointStrc tSize = GetRectInlined_1401F6960(pOuter).tSize;
            const float fScale = pOuter->fScale;
            tAt = (Vector2_1401F6960(tSize) * Vector2_1401F6960(pWidget->fAnchorX, pWidget->fAnchorY) + tAt) * fScale;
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
    const D2UIRectStrc tWidgetRect = GetRectInlined_1401F6960(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

extern const unsigned char g_0000000141D705D0[];           // 0x0000000141D705D0
// A color: blue, green, red and a spare byte.
struct Color_1401DE7F0
{
    unsigned char nBlue;                               // +0x00
    unsigned char nGreen;                              // +0x01
    unsigned char nRed;                                // +0x02
    unsigned char nSpare;                              // +0x03
};
extern const Color_1401DE7F0 g_0000000141E164B8[];     // 0x0000000141E164B8
void sub_0000000140527430(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x0000000140527430

struct Unit;
struct UIWidgets_1401F6960
{
    char _unk0x000[0x190];
    D2UIWidgetStrc* pGrid;                             // +0x190
};
struct UI
{
    char _unk0x00[0xD0];
    UIWidgets_1401F6960* pWidgets;                     // +0xD0
};
extern UI* g_0000000141EF6910;                         // 0x0000000141EF6910
extern char g_0000000141EBE4B7;                        // 0x0000000141EBE4B7
extern int g_PlayerIndex;                              // 0x0000000141EBE5EC
extern int g_0000000141EDB0CC;                         // 0x0000000141EDB0CC
extern int g_0000000141EDB0D4;                         // 0x0000000141EDB0D4

struct Object_140167190
{
    bool b00;                                          // +0x00
    void* p08;                                         // +0x08
    void* p10;                                         // +0x10
    void* p18;                                         // +0x18
    void* p20;                                         // +0x20
};
Object_140167190* sub_0000000140167190();              // 0x0000000140167190
Unit* sub_0000000140073B10(int nId);                   // 0x0000000140073B10
void* GetPlayerData(Unit*);                            // 0x000000014027D6D0
struct sub_0000000140226610_Target;
bool sub_00000001401A3BA0(sub_0000000140226610_Target* pTarget);   // 0x00000001401A3BA0
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct Grid_1401F4380
{
    void DrawItem(Unit* pItem);                        // 0x00000001401F4380
};
struct TipWidget_140673810;
void sub_0000000140673810(TipWidget_140673810* pWidget);   // 0x0000000140673810

inline Point GetPosition_1401F6960(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    return *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pWidget), &tHome);
}

inline D2UIRectStrc MakeRect_1401F6960(Point tPlace, D2UIPointStrc tSize)
{
    return D2UIRectStrc(tPlace.x, tPlace.y, tSize.nX, tSize.nY);
}

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_1401F6960(D2UIWidgetStrc* pWidget)
{
    return MakeRect_1401F6960(GetPosition_1401F6960(pWidget), pWidget->sub_00000001401891A0());
}

inline unsigned char GetColor_1401F6960(int nKind)
{
    return static_cast<unsigned int>(nKind) <= 4 ? g_0000000141D705D0[nKind] : 0;
}

inline void DrawFrame_1401F6960(const D2UIRectStrc& tRect, unsigned char nColor)
{
    const int nX1 = tRect.tPosition.nX;
    const int nY1 = tRect.tPosition.nY;
    const int nX2 = tRect.tSize.nX + tRect.tPosition.nX;
    const int nY2 = tRect.tSize.nY + tRect.tPosition.nY;
    if (nX2 < nX1 || nY2 < nY1)
        return;
    const Color_1401DE7F0 tColor = g_0000000141E164B8[nColor];
    sub_0000000140527430(nX1, nY1, nX2, nY2, tColor.nBlue, tColor.nGreen, tColor.nRed, 0, 1);
}

// The player's items; only the item held by the cursor is read here.
struct Inventory_1401F6960
{
    int nSignature;                                    // +0x00
    char _unk0x04[0x3C];
    sub_0000000140226610_Target* pCursorItem;          // +0x40
};

inline sub_0000000140226610_Target* GetCursorItem_1401F6960(Unit* pPlayer)
{
    if (!pPlayer)
        return nullptr;
    const Inventory_1401F6960* const pInventory = static_cast<Inventory_1401F6960*>(GetPlayerData(pPlayer));
    if (!pInventory || pInventory->nSignature != 0x01020304)
        return nullptr;
    return pInventory->pCursorItem;
}

// Draws a grid: a frame in the color that says whether the held item can go in, when it's the one under the cursor,
// then the item in it and what the base widget draws.
// 0x00000001401F6960
void sub_00000001401F6960(D2UIWidgetStrc* pGrid)
{
    if (g_0000000141EBE4B7 && g_0000000141EF6910->pWidgets->pGrid == pGrid && !sub_0000000140167190()->p20)
    {
        const bool bFits = sub_00000001401A3BA0(GetCursorItem_1401F6960(sub_0000000140073B10(g_PlayerIndex)));
        const D2UIRectStrc tShown = GetScreenRect_1401F6960(pGrid);
        DrawFrame_1401F6960(tShown, GetColor_1401F6960(bFits ? 1 : 0));
    }

    Unit* pItem = nullptr;
    if (g_0000000141EDB0CC == 2)
        pItem = sub_000000014006DD30(g_0000000141EDB0D4, 4);
    reinterpret_cast<Grid_1401F4380*>(pGrid)->DrawItem(pItem);
    sub_0000000140673810(reinterpret_cast<TipWidget_140673810*>(pGrid));
}
