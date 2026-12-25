typedef unsigned char uint8_t;
struct Unit;
struct Widget;
struct UI;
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
    D2UIRectStrc(const D2UIPointStrc& tPos, const D2UIPointStrc& tSz) : tPosition(tPos), tSize(tSz) {}
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    D2UIPointStrc sub_0000000140154A90() const;   // 0x0000000140154A90
};
struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380

struct Manager_140603F60
{
    unsigned char pad000[0x190];
    Widget* pHovered;                                  // +0x190
};
struct State_140603F60
{
    unsigned char pad00[0xD0];
    Manager_140603F60* pManager;                       // +0xD0
};
struct Object_140138CB0
{
    bool b00;    // 0x00
    void* p08;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
};
struct Inventory
{
    unsigned int signature;                            // +0x00
    char pad04[0x40 - 0x04];
    Unit* cursor;                                      // +0x40
};
struct Grid_1401B1BA0
{
    void DrawItem(Unit* pItem);   // 0x00000001401B1BA0
};
struct TipWidget_140603F60;
struct UnitHashTable_140067470;
struct sub_0000000140226610_Target;

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE6C;   // 0x0000000141DEBE6C
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct UnitHashTable_140067470
{
    void* apUnits[128];
};
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
bool USEITEM_ClickMsg(sub_0000000140226610_Target* pTarget);   // 0x0000000140166450
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140603F60(TipWidget_140603F60* pWidget);   // 0x0000000140603F60

extern const unsigned char g_0000000141C813C4[];           // 0x0000000141C813C4
// A color: blue, green, red and a spare byte.
struct Color_14019BF50
{
    unsigned char nBlue;                               // +0x00
    unsigned char nGreen;                              // +0x01
    unsigned char nRed;                                // +0x02
    unsigned char nSpare;                              // +0x03
};
extern const Color_14019BF50 g_0000000141D27238[];     // 0x0000000141D27238
void sub_00000001404B8B60(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x00000001404B8B60

// Where a widget is on the screen and how big it is there.
inline D2UIRectStrc GetScreenRect_1401B3E00(D2UIWidgetStrc* pWidget)
{
    Point tHome;
    D2UIRectStrc tRect;
    tRect.tPosition = *reinterpret_cast<D2UIPointStrc*>(PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(pWidget), &tHome));
    tRect.tSize = pWidget->sub_0000000140154A90();
    return tRect;
}
inline void DrawBox(int nX1, int nY1, int nX2, int nY2, unsigned char nColor)
{
    if (nX2 < nX1 || nY2 < nY1)
        return;
    const Color_14019BF50 tColor = g_0000000141D27238[nColor];
    sub_00000001404B8B60(nX1, nY1, nX2, nY2, tColor.nBlue, tColor.nGreen, tColor.nRed, 0, 1);
}
inline void DrawFrame_1401B3E00(const D2UIRectStrc& tRect, const unsigned char& nColor)
{
    const int nX1 = tRect.tPosition.nX;
    const int nY1 = tRect.tPosition.nY;
    const int nX2 = tRect.tSize.nX + tRect.tPosition.nX;
    const int nY2 = tRect.tSize.nY + tRect.tPosition.nY;
    DrawBox(nX1, nY1, nX2, nY2, nColor);
}
inline unsigned char GetColor(int nKind)
{
    return static_cast<unsigned int>(nKind) <= 4 ? g_0000000141C813C4[nKind] : 0;
}
inline void DrawState(D2UIWidgetStrc* pWidget, bool bUsable)
{
    const D2UIRectStrc tShown = GetScreenRect_1401B3E00(pWidget);
    DrawFrame_1401B3E00(tShown, GetColor(bUsable ? 1 : 0));
}
static __forceinline Unit* GetCursorItem()
{
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer) return nullptr;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pPlayer);
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->cursor;
}
static __forceinline bool IsHovered(const D2UIWidgetStrc* pWidget)
{
    return ((State_140603F60*)g_0000000141E076A8)->pManager->pHovered == (const Widget*)pWidget;
}
static __forceinline Unit* GetUnit(int nUnitType, int nUnitId)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
static __forceinline Unit* GetHeldItem()
{
    Unit* pItem = nullptr; if (g_0000000141DEBE64 == 2) pItem = GetUnit(4, g_0000000141DEBE6C); return pItem;
}

// Draws the slot: a frame around it while the pointer is on it, in one color when the item on the cursor can be used and in another when not, then the item in it and its tip.
// 0x00000001401B3E00
void sub_00000001401B3E00(D2UIWidgetStrc* pWidget)
{
    if (g_0000000141DCF25F && IsHovered(pWidget) && !sub_0000000140138CB0()->p20)
    {
        const bool bUsable = USEITEM_ClickMsg(reinterpret_cast<sub_0000000140226610_Target*>(GetCursorItem()));
        DrawState(pWidget, bUsable);
    }
    reinterpret_cast<Grid_1401B1BA0*>(pWidget)->DrawItem(GetHeldItem());
    sub_0000000140603F60(reinterpret_cast<TipWidget_140603F60*>(pWidget));
}
