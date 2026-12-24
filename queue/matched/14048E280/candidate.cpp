// iblis: std:c++17
#include <stdlib.h>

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
    PanelGroup* pGroup;                     // 0x0D0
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
        if (const int bHeld = pControl->bPressed && g_0000000141E076A8->pGroup->pActive == pControl)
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
template <class T>
struct Optional
{
    T tValue;
    bool bHasValue;

    __forceinline void Set(const T& tNew)
    {
        tValue = tNew;
        bHasValue = true;
    }
    __forceinline void Assign(const T& tNew)
    {
        if (bHasValue)
            tValue = tNew;
        else
        {
            tValue = tNew;
            bHasValue = true;
        }
    }
    __forceinline T ValueOr(T tOther) const { return bHasValue ? tValue : tOther; }
};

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
    virtual void OnShow();                  // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[0xBF];
    bool bHasSelection;                     // 0x110
    char unk0x111[0x37];
    int nSelected;                          // 0x148
    char unk0x14C[0x42E];
    bool bDisabled;                         // 0x57A
};

struct D2CharacterInfo
{
    char unk0x00[8];
    unsigned long long nId;                 // 0x008
    char unk0x10[0x112];
    unsigned short wSaveFlags;              // 0x122
    unsigned char nGameType;                // 0x124
};

struct View_14048E280
{
    const char* pData;
    unsigned long long nSize;
};
struct Object_140C4D2B0
{
    char unk0x00[0x58];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x100];
    Widget* pGamesList;                     // 0x168
    Widget* pPlayersList;                   // 0x170
    Widget* pJoinButton;                    // 0x178
    char unk0x180[0x90];
    Widget* apDifficulty[3];                // 0x210
    char aGames[0xE80];                     // 0x228
    View_14048E280 tSelected;               // 0x10A8
    Widget* pFilter;                        // 0x10B8
    char unk0x10C0[0x39];
    bool b10F9;                             // 0x10F9
    char unk0x10FA;
    bool bFilterVisible;                    // 0x10FB
    char unk0x10FC[0xC];
    unsigned long long n1108;               // 0x1108
    char unk0x1110[0x138];
    unsigned long long n1248;               // 0x1248
    char unk0x1250[0xD0];
    unsigned long long n1320;               // 0x1320
    char unk0x1328[0x3E8];
    int nOldIndex;                          // 0x1710
};

Widget* sub_00000001404922A0();   // 0x00000001404922A0
void sub_00000001406016E0(Widget* pWidget, void* pArg);   // 0x00000001406016E0
// iblis: differs the same object under the type this unit uses
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the same object under the type this unit uses
struct Registry_140B8B7B0
{
    char unk0x00[0x553F38];
    int nJoinState;                         // 0x554408
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_000000014060C1B0(Widget* pWidget, unsigned char nMode);   // 0x000000014060C1B0
// iblis: differs the same object under the type this unit uses
void sub_00000001404920D0(Object_140C4D2B0* pThis, int nFilter, int nArg);   // 0x00000001404920D0
void sub_0000000140492330(Object_140C4D2B0* pThis);   // 0x0000000140492330
Widget* UI_FindDescendantByName(void* pRoot, const char* szName);   // 0x00000001405F7CC0
// iblis: differs the same object under the type this unit uses
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs the same object under the type this unit uses
WidgetType* sub_0000000140618850();   // 0x0000000140618850
void sub_0000000140610380(void* pQueue);   // 0x0000000140610380
void sub_00000001406105E0(Widget* pOwner);   // 0x00000001406105E0
// iblis: differs the same object under the type this unit uses
void sub_0000000140619300(Widget* pScrollBar, float fRatio, bool bManual);   // 0x0000000140619300
// iblis: differs the same object under the type this unit uses
void sub_0000000140492A60(void* pArray);   // 0x0000000140492A60
// iblis: differs the same object under the type this unit uses
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
void sub_0000000140491F40(Object_140C4D2B0* self, bool focus);   // 0x0000000140491F40
// iblis: differs the same object under the type this unit uses
void sub_0000000140491E90(Object_140C4D2B0* pThis);   // 0x0000000140491E90

extern Optional<int> g_0000000141D26978;   // 0x0000000141D26978
extern Optional<unsigned long long> g_0000000141D26980;   // 0x0000000141D26980
extern Optional<int> g_0000000141D26990;   // 0x0000000141D26990
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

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

inline void SetButtonEnabled(Widget* pButton, bool bEnabled)
{
    if (!pButton)
        return;
    if (!bEnabled)
    {
        pButton->bDisabled = true;
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)pButton);
    }
    else
    {
        pButton->bDisabled = false;
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)pButton);
    }
}

__forceinline void SetDifficultyFilter(Object_140C4D2B0* pThis, int nFilter)
{
    unsigned int nMask = 1;
    for (int i = 0; i < 3; ++i)
    {
        if (pThis->apDifficulty[i])
            sub_000000014060C1B0(pThis->apDifficulty[i], (nFilter & nMask) != 0);
        nMask = _rotl(nMask, 1);
    }
}

inline void ClearSelection(Widget* pList)
{
    if (pList->bHasSelection && pList->nSelected != -1)
    {
        pList->nSelected = -1;
        sub_00000001406105E0(pList);
    }
}

// Shows the lobby's list of games: which difficulties the character may join, the filters it had and an empty list.
// 0x000000014048E280
void sub_000000014048E280(Object_140C4D2B0* pThis)
{
    pThis->tSelected = {};
    if (Widget* pLegend = sub_00000001404922A0())
        sub_00000001406016E0(pLegend, nullptr);
    D2CharacterInfo* pCharacter = sub_000000014047D030();
    if (pCharacter)
    {
        const unsigned short nProgress = pCharacter->wSaveFlags & 0x1F00;
        bool bNightmare;
        bool bHell;
        if (pCharacter->nGameType == 1)
        {
            bNightmare = nProgress >= 0x400;
            bHell = nProgress >= 0x800;
        }
        else
        {
            bNightmare = nProgress >= 0x500;
            bHell = nProgress >= 0xA00;
        }
        int nFilter = 1;
        if (bHell)
            nFilter |= 4;
        if (bNightmare)
            nFilter |= 2;
        SetButtonEnabled(pThis->apDifficulty[1], bNightmare);
        SetButtonEnabled(pThis->apDifficulty[2], bHell);
        Registry_140B8B7B0* pState = sub_0000000140B8B7B0();
        if (!pState->nJoinState)
            pState->nJoinState = 2;
        if (g_0000000141D26980.bHasValue && g_0000000141D26980.tValue == pCharacter->nId)
        {
            if (g_0000000141D26978.bHasValue)
                nFilter = g_0000000141D26978.tValue;
            else
                g_0000000141D26978.Set(nFilter);
            SetDifficultyFilter(pThis, nFilter);
        }
        else
        {
            g_0000000141D26978.Set(nFilter);
            SetDifficultyFilter(pThis, nFilter);
            g_0000000141D26980.Assign(pCharacter->nId);
        }
        sub_00000001404920D0(pThis, g_0000000141D26990.ValueOr(-1), 0);
    }
    sub_0000000140492330(pThis);
    if (pThis->pFilter)
    {
        pThis->pFilter->SetEnabled(pThis->bFilterVisible);
        pThis->pFilter->SetVisible(pThis->bFilterVisible);
    }
    if (Widget* pClose = UI_CastWidget(UI_FindDescendantByName(pThis, "CloseButton"), sub_00000001405FC760))
    {
        const bool bShow = !(*(bool*)&g_0000000141DCF25F);
        pClose->SetVisible(bShow);
        pClose->SetEnabled(bShow);
    }
    sub_0000000140610380(pThis->pPlayersList);
    ClearSelection(pThis->pGamesList);
    sub_0000000140610380(pThis->pGamesList);
    if (Widget* pScroll = UI_CastWidget(UI_FindDescendantByName(pThis, "GamesListScrollBar"), sub_0000000140618850))
        sub_0000000140619300(pScroll, 0.0f, true);
    sub_0000000140492A60(pThis->aGames);
    pThis->n1320 = 0;
    pThis->n1248 = 0;
    if (pThis->pJoinButton)
    {
        pThis->pJoinButton->SetVisible(false);
        pThis->pJoinButton->SetEnabled(false);
    }
    pThis->nOldIndex = -1;
    pThis->b10F9 = false;
    pThis->n1108 = 0;
    sub_00000001405FECC0(pThis);
    sub_0000000140491F40(pThis, true);
    sub_0000000140491E90(pThis);
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->OnShow();
    }
}
