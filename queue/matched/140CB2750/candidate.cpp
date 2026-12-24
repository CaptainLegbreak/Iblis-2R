// iblis: std:c++17
// The link knew which registers these two leave alone.
#include <cstring>
#include <emmintrin.h>
namespace Known_1405FE710
{
struct Color_1405FE710
{
    float r, g, b, a;
};
struct Point_1405FE710
{
    int x;
    int y;
    Point_1405FE710() : x(0), y(0) {}
    Point_1405FE710(int nX, int nY) : x(nX), y(nY) {}
    Point_1405FE710(const Point_1405FE710& t) : x(t.x), y(t.y) {}
    Point_1405FE710& operator=(const Point_1405FE710& t) { x = t.x; y = t.y; return *this; }
    Point_1405FE710 operator+(const Point_1405FE710& t) const { Point_1405FE710 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_1405FE710& operator+=(const Point_1405FE710& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x610];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_1405FE710 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_1405FE710 tNormalTint;            // 0x6F8
    Color_1405FE710 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_1405FE710 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_1405FE710 tPressedOffset;         // 0x948
    Point_1405FE710 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_1405FE710 tTextShift;             // 0x9C0
};

inline void SetTextPosition(Control* pControl, Point_1405FE710 tPosition)
{
    pControl->tTextPosition = pControl->tTextShift + tPosition;
}

// Shows a control as disabled: its frame and tint, or the normal ones where it has none of its own, and its text in place.
// 0x00000001405FE710
static __declspec(noinline) void sub_00000001405FE710(Control* pControl)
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
namespace Known_1405FE7B0
{
struct Color_1405FE710
{
    float r, g, b, a;
};
struct Point_1405FE710
{
    int x;
    int y;
    Point_1405FE710() : x(0), y(0) {}
    Point_1405FE710(int nX, int nY) : x(nX), y(nY) {}
    Point_1405FE710(const Point_1405FE710& t) : x(t.x), y(t.y) {}
    Point_1405FE710& operator=(const Point_1405FE710& t) { x = t.x; y = t.y; return *this; }
    Point_1405FE710 operator+(const Point_1405FE710& t) const { Point_1405FE710 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_1405FE710& operator+=(const Point_1405FE710& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x579];
    bool bPressed;                          // 0x579
    char unk0x57A[0x96];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_1405FE710 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_1405FE710 tNormalTint;            // 0x6F8
    Color_1405FE710 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_1405FE710 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_1405FE710 tPressedOffset;         // 0x948
    Point_1405FE710 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_1405FE710 tTextShift;             // 0x9C0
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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// A copy of the sum, handed on by reference (non-original: it settles the registers as the original has them).
__forceinline Point_1405FE710 CopyOf(const Point_1405FE710& tPoint)
{
    Point_1405FE710 tCopy = tPoint;
    const Point_1405FE710& tResult = tCopy;
    return tResult;
}

inline void SetFrame(Control* pControl, int nFrame)
{
    pControl->nCurrentFrame = nFrame;
    const Point_1405FE710 tShift = pControl->tTextShift;
    if (nFrame == pControl->nPressedFrame)
        pControl->tTextPosition = tShift + CopyOf(pControl->tTextOffset + pControl->tPressedOffset);
    else
        pControl->tTextPosition = tShift + pControl->tTextOffset;
}

// Shows a control as enabled again: when it has its disabled frame, the pressed or the normal one, and its text in place.
// 0x00000001405FE7B0
static __declspec(noinline) void sub_00000001405FE7B0(Control* pObject)
{
    Control* pThis = pObject;
    Control*& pControl = pThis;
    if (pControl->nCurrentFrame == pControl->nDisabledFrame)
    {
        int nFrame;
        if (const int bHeld = pControl->bPressed && g_0000000141E076A8->group->pActive == pControl)
            nFrame = pControl->nPressedFrame;
        else
            nFrame = pControl->nFrame;
        SetFrame(pControl, nFrame);
    }
    const Color_1405FE710& tTint = pControl->tDisabledTint;
    pControl->tColor = tTint;
    pControl->fAlpha = tTint.a;
}
}

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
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
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
WidgetType* sub_000000014061B110();   // 0x000000014061B110
struct Panel_140CB2750
{
    char unk0x000[0x168];
    Widget* pNormal;                        // 0x168
    Widget* pNightmare;                     // 0x170
    Widget* pHell;                          // 0x178
    Widget* p180;                           // 0x180
    Widget* pCreate;                        // 0x188
    Widget* pNameLabel;                     // 0x190
    Widget* pName;                          // 0x198
    Widget* pPasswordLabel;                 // 0x1A0
    Widget* pPassword;                      // 0x1A8
    Widget* pDescriptionLabel;              // 0x1B0
    Widget* pDescription;                   // 0x1B8
    Widget* pMaxPlayers;                    // 0x1C0
    Widget* pMaxLevel;                      // 0x1C8
    Widget* pLimitLevel;                    // 0x1D0
    Widget* pItemSpacing;                   // 0x1D8
    Widget* pFriendsJoin;                   // 0x1E0
    Widget* pTerrorZones;                   // 0x1E8
};
void sub_0000000140CB4000(Panel_140CB2750* pThis);   // 0x0000000140CB4000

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
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

// Finds the create game panel's parts and sets it up.
// 0x0000000140CB2750
void sub_0000000140CB2750(Panel_140CB2750* pThis)
{
    Widget* pRoot = reinterpret_cast<Widget*>(pThis);
    pThis->pCreate = UI_CastWidget(UI_FindDescendantByName(pRoot, "CreateGameButton"), sub_00000001405FC760);
    SetDisabled(pThis->pCreate, true);
    pThis->pNameLabel = UI_CastWidget(UI_FindDescendantByName(pRoot, "GameName"), sub_00000001406063D0);
    pThis->pName = UI_CastWidget(UI_FindDescendantByName(pRoot, "GameNameInput"), sub_00000001406120A0);
    pThis->pPasswordLabel = UI_CastWidget(UI_FindDescendantByName(pRoot, "Password"), sub_00000001406063D0);
    pThis->pPassword = UI_CastWidget(UI_FindDescendantByName(pRoot, "PasswordInput"), sub_00000001406120A0);
    pThis->pDescriptionLabel = UI_CastWidget(UI_FindDescendantByName(pRoot, "GameDescription"), sub_00000001406063D0);
    pThis->pDescription = UI_CastWidget(UI_FindDescendantByName(pRoot, "DescriptionInput"), sub_00000001406120A0);
    pThis->pMaxPlayers = UI_CastWidget(UI_FindDescendantByName(pRoot, "MaxPlayersInput"), sub_000000014061B110);
    pThis->pMaxLevel = UI_CastWidget(UI_FindDescendantByName(pRoot, "MaxLevelDifferenceInput"), sub_000000014061B110);
    pThis->pLimitLevel = UI_CastWidget(UI_FindDescendantByName(pRoot, "CharacterDifferenceToggle"), sub_000000014060BB50);
    pThis->pFriendsJoin = UI_CastWidget(UI_FindDescendantByName(pRoot, "AllowBnetFriendsJoinCheckbox"), sub_000000014060BB50);
    pThis->pItemSpacing = UI_CastWidget(UI_FindDescendantByName(pRoot, "ItemSpacingCheckbox"), sub_000000014060BB50);
    pThis->pTerrorZones = UI_CastWidget(UI_FindDescendantByName(pRoot, "DesecratedZonesCheckbox"), sub_000000014060BB50);
    pThis->pNormal = UI_CastWidget(UI_FindDescendantByName(pRoot, "DifficultyNormal"), sub_00000001405FC760);
    pThis->pNightmare = UI_CastWidget(UI_FindDescendantByName(pRoot, "DifficultyNightmare"), sub_00000001405FC760);
    pThis->pHell = UI_CastWidget(UI_FindDescendantByName(pRoot, "DifficultyHell"), sub_00000001405FC760);
    sub_0000000140CB4000(pThis);
}
