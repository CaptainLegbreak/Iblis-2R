// iblis: std:c++17
// The link knew which registers these two leave alone.
#include "D2Assert.h"
#include <cstring>
#include <emmintrin.h>
namespace Known_14066E050
{
struct Color_14066E050
{
    float r, g, b, a;
};
struct Point_14066E050
{
    int x;
    int y;
    Point_14066E050() : x(0), y(0) {}
    Point_14066E050(int nX, int nY) : x(nX), y(nY) {}
    Point_14066E050(const Point_14066E050& t) : x(t.x), y(t.y) {}
    Point_14066E050& operator=(const Point_14066E050& t) { x = t.x; y = t.y; return *this; }
    Point_14066E050 operator+(const Point_14066E050& t) const { Point_14066E050 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_14066E050& operator+=(const Point_14066E050& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x610];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_14066E050 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_14066E050 tNormalTint;            // 0x6F8
    Color_14066E050 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_14066E050 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_14066E050 tPressedOffset;         // 0x948
    Point_14066E050 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_14066E050 tTextShift;             // 0x9C0
};

inline void SetTextPosition(Control* pControl, Point_14066E050 tPosition)
{
    pControl->tTextPosition = pControl->tTextShift + tPosition;
}

// Shows a control as disabled: its frame and tint, or the normal ones where it has none of its own, and its text in place.
// 0x000000014066E050
static __declspec(noinline) void sub_000000014066E050(Control* pControl)
{
    int nFrame;
    if (pControl->nDisabledFrame >= 0)
    {
        nFrame = pControl->nDisabledFrame;
        pControl->nCurrentFrame = nFrame;
    }
    else
    {
        nFrame = pControl->nFrame;
        pControl->nCurrentFrame = nFrame;
    }
    pControl->tColor = pControl->nDisabledFrame >= 0 ? pControl->tDisabledTint : pControl->tNormalTint;
    if (pControl->nDisabledFrame >= 0)
        pControl->fAlpha = pControl->tDisabledTint.a;
    else
        pControl->fAlpha = pControl->tNormalTint.a;
    if (nFrame == pControl->nPressedFrame)
        SetTextPosition(pControl, pControl->tTextOffset + pControl->tPressedOffset);
    else
        SetTextPosition(pControl, pControl->tTextOffset);
}
}
namespace Known_14066E0F0
{
struct Color_14066E050
{
    float r, g, b, a;
};
struct Point_14066E050
{
    int x;
    int y;
    Point_14066E050() : x(0), y(0) {}
    Point_14066E050(int nX, int nY) : x(nX), y(nY) {}
    Point_14066E050(const Point_14066E050& t) : x(t.x), y(t.y) {}
    Point_14066E050& operator=(const Point_14066E050& t) { x = t.x; y = t.y; return *this; }
    Point_14066E050 operator+(const Point_14066E050& t) const { Point_14066E050 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_14066E050& operator+=(const Point_14066E050& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x579];
    bool bPressed;                          // 0x579
    char unk0x57A[0x96];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_14066E050 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_14066E050 tNormalTint;            // 0x6F8
    Color_14066E050 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_14066E050 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_14066E050 tPressedOffset;         // 0x948
    Point_14066E050 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_14066E050 tTextShift;             // 0x9C0
};

struct PanelGroup
{
    char unk0x000[0x178];
    Control* pActive;                       // 0x178
};
struct UI
{
    char unk0x00[0xD0];
    PanelGroup* group;                     // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// A copy of the sum, handed on by reference (non-original: it settles the registers as the original has them).
__forceinline Point_14066E050 CopyOf(const Point_14066E050& tPoint)
{
    Point_14066E050 tCopy = tPoint;
    const Point_14066E050& tResult = tCopy;
    return tResult;
}

inline void SetFrame(Control* pControl, int nFrame)
{
    pControl->nCurrentFrame = nFrame;
    const Point_14066E050 tShift = pControl->tTextShift;
    if (nFrame == pControl->nPressedFrame)
        pControl->tTextPosition = tShift + CopyOf(pControl->tTextOffset + pControl->tPressedOffset);
    else
        pControl->tTextPosition = tShift + pControl->tTextOffset;
}

// Shows a control as enabled again: when it has its disabled frame, the pressed or the normal one, and its text in place.
// 0x000000014066E0F0
static __declspec(noinline) void sub_000000014066E0F0(Control* pObject)
{
    Control* pThis = pObject;
    Control*& pControl = pThis;
    if (pControl->nCurrentFrame == pControl->nDisabledFrame)
    {
        int nFrame;
        if (const int bHeld = pControl->bPressed && g_0000000141EF6910->group->pActive == pControl)
            nFrame = pControl->nPressedFrame;
        else
            nFrame = pControl->nFrame;
        SetFrame(pControl, nFrame);
    }
    const Color_14066E050& tTint = pControl->tDisabledTint;
    pControl->tColor = tTint;
    pControl->fAlpha = tTint.a;
}
}

struct OptionalInt_140CD1830
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
    int ValueOr(int nOther) const { return bHasValue ? nValue : nOther; }
};
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
#pragma pack(push, 4)
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void OnClick(unsigned long long nAction);   // +0x98
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x4DC];
    unsigned long long nAction;             // 0x544
    char unk0x54C[0x2E];
    bool bDisabled;                         // 0x57A
};
#pragma pack(pop)
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
struct D2UnitStrc;
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
void sub_000000014019E720(int nUnused, int nTab);   // 0x000000014019E720
struct Owner;
Widget* sub_000000014019E660(Owner* self, int id);   // 0x000000014019E660
struct SpriteHolder_140663EB0;
struct Image_14066DC40
{
    void SetSprite(SpriteHolder_140663EB0* pSprite);   // 0x000000014066DC40
};
void sub_000000014066DD50(Widget* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
namespace Known_140655C30
{
struct UI { char pad[0xB9]; bool bEnabled; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

// 0x0000000140655C30
static __declspec(noinline) bool sub_0000000140655C30()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}
}
struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* pRoomEx;                  // 0x18
};
struct D2DynamicPathStrc
{
    char unk0x00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
// Inlined across files (LTCG).
inline D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return 0;
    }
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pRoomEx->pLevel->nLevelId;
}
struct Waypoint_14019D470
{
    int nLevelId;                           // 0x00
    bool bKnown;                            // 0x04
};
extern Waypoint_14019D470 g_0000000141D705F0[];   // 0x0000000141D705F0
extern int g_0000000141D705EC;   // 0x0000000141D705EC
struct TerrorLevel
{
    int nZone;                              // 0x00
    int nLevelId;                           // 0x04
    char unk0x08[8];
};
struct Settings_077F30
{
    char unk0x00[0x80];
    TerrorLevel* pTerrorLevels;             // 0x80
    unsigned long long nTerrorLevels;       // 0x88
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Color
{
    float r, g, b, a;
};
struct WaypointButton
{
    char unk0x000[0x7D4];
    Color tColor;                           // 0x7D4
    char unk0x7E4[0x178];
    Color tDisabledColor;                   // 0x95C
};
struct ImageWidget
{
    char unk0x000[0x90];
    int nFrame;                             // 0x090
    char unk0x094[0x9C];
    char aSprite[8];                        // 0x130
};
struct Tabs_14019DE70
{
    char unk0x000[0x558];
    int nTabs;                              // 0x558
};
struct Panel_14019DE70
{
    char unk0x000[0x170];
    Tabs_14019DE70* pTabs;                  // 0x170
    char unk0x178[4];
    int nCurrentFirst;                      // 0x17C
    int nCurrentSecond;                     // 0x180
    int nKnownFirst;                        // 0x184
    int nKnownSecond;                       // 0x188
    Color tKnownColor;                      // 0x18C
    Color tCurrentColor;                    // 0x19C
    Color tUnknownColor;                    // 0x1AC
    Color tTerrorColor;                     // 0x1BC
};

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

inline Widget* GetChild(Widget* pWidget, int nChild)
{
    if (nChild < 0 || static_cast<unsigned int>(nChild) >= pWidget->nChildren)
        return nullptr;
    return pWidget->ppChildren[nChild];
}
template <class T>
struct Table
{
    T* pFirst;

    __forceinline T& operator[](unsigned long long n) const { return pFirst[n]; }
};
// The table read through a small class: the compiler then makes the table's address again where it is needed next.
inline Waypoint_14019D470& GetWaypoint(int nIndex)
{
    Table<Waypoint_14019D470> tTable;
    tTable.pFirst = g_0000000141D705F0;
    const Table<Waypoint_14019D470>& tRef = tTable;
    const long long nAt = nIndex;
    const long long& nRef = nAt;
    return tRef.pFirst[nRef];
}
inline bool IsTerrorLevel(int nLevelId)
{
    TerrorLevel* pLevel = g_0000000141E11688->pTerrorLevels;
    TerrorLevel* const pEnd = pLevel + g_0000000141E11688->nTerrorLevels;
    for (; pLevel != pEnd; ++pLevel)
    {
        if (pLevel->nLevelId == nLevelId)
            return true;
    }
    return false;
}
inline void SetSprite(Widget* pButton, Widget* pImage)
{
    reinterpret_cast<Image_14066DC40*>(pButton)->SetSprite(reinterpret_cast<SpriteHolder_140663EB0*>(reinterpret_cast<ImageWidget*>(pImage)->aSprite));
}

// Fills the waypoint panel's tabs: the level the player is in, the levels he can go to, and which of them are terrorized.
// 0x000000014019DE70
void sub_000000014019DE70(Panel_14019DE70* pThis)
{
    Widget* pSelectable = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "SelectableButton"), sub_000000014066BE80);
    Widget* pCurrent = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "CurrentButton"), sub_000000014066BE80);
    Widget* pFocus = nullptr;
    for (int i = 0; i < pThis->pTabs->nTabs; ++i)
    {
        sub_000000014019E720(i, i);
        Widget* pTab = sub_000000014019E660(reinterpret_cast<Owner*>(pThis), i);
        const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(sub_0000000140073B10(g_PlayerIndex)));
        for (int j = 0; j < g_0000000141D705EC; ++j)
        {
            Widget* pButton = UI_CastWidget(GetChild(pTab, j), sub_000000014066C0A0);
            if (!pButton)
                continue;
            WaypointButton* pColors = reinterpret_cast<WaypointButton*>(pButton);
            if (GetWaypoint(j).nLevelId == nLevelId)
            {
                SetSprite(pButton, pCurrent);
                sub_000000014066DD50(pButton, pThis->nCurrentFirst, pThis->nCurrentSecond, OptionalInt_140CD1830(), OptionalInt_140CD1830());
                pColors->tColor = pThis->tCurrentColor;
                pButton->bDisabled = true;
                Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
                Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
                pFocus = pFocus ? pFocus : pButton;
            }
            else if (g_0000000141D705F0[j].bKnown)
            {
                SetSprite(pButton, pSelectable);
                sub_000000014066DD50(pButton, pThis->nKnownFirst, pThis->nKnownSecond, OptionalInt_140CD1830(), OptionalInt_140CD1830());
                pColors->tColor = pThis->tKnownColor;
                pButton->bDisabled = false;
                Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
            }
            Widget* pTerror = UI_CastWidget(sub_0000000140667550(pButton, "TerrorZone"), sub_000000014066BE80);
            if (!pTerror)
                continue;
            if (IsTerrorLevel(g_0000000141D705F0[j].nLevelId))
            {
                if (Known_140655C30::sub_0000000140655C30())
                {
                    if (g_0000000141D705F0[j].nLevelId == nLevelId)
                        reinterpret_cast<ImageWidget*>(pTerror)->nFrame = 1;
                    else
                        reinterpret_cast<ImageWidget*>(pTerror)->nFrame = g_0000000141D705F0[j].bKnown ? 0 : 2;
                    pColors->tColor = pThis->tTerrorColor;
                    pColors->tDisabledColor = pThis->tTerrorColor;
                    pTerror->SetEnabled(true);
                }
                else
                {
                    pColors->tColor = pThis->tTerrorColor;
                    pColors->tDisabledColor = pThis->tTerrorColor;
                }
            }
            else
            {
                pColors->tDisabledColor = pThis->tUnknownColor;
                pTerror->SetEnabled(false);
            }
        }
    }
    if (pFocus && g_0000000141EBE4B7)
        pFocus->OnClick(pFocus->nAction);
}
