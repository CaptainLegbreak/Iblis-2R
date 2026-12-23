// iblis: std:c++17
#include <stdlib.h>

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
    PanelGroup* pGroup;                     // 0x0D0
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
        if (const int bHeld = pControl->bPressed && g_0000000141EF6910->pGroup->pActive == pControl)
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

struct View_1404DAA60
{
    const char* pData;
    unsigned long long nSize;
};
struct Object_140CC84C0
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
    View_1404DAA60 tSelected;               // 0x10A8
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

Widget* sub_00000001404DEA80();   // 0x00000001404DEA80
void sub_0000000140670F90(Widget* pWidget, void* pArg);   // 0x0000000140670F90
// iblis: differs the same object under the type this unit uses
D2CharacterInfo* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the same object under the type this unit uses
struct Registry_140C062C0
{
    char unk0x00[0x554408];
    int nJoinState;                         // 0x554408
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_000000014067BB50(Widget* pWidget, unsigned char nMode);   // 0x000000014067BB50
// iblis: differs the same object under the type this unit uses
void sub_00000001404DE8B0(Object_140CC84C0* pThis, int nFilter, int nArg);   // 0x00000001404DE8B0
void sub_00000001404DEB10(Object_140CC84C0* pThis);   // 0x00000001404DEB10
Widget* UI_FindDescendantByName(void* pRoot, const char* szName);   // 0x0000000140667600
// iblis: differs the same object under the type this unit uses
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs the same object under the type this unit uses
WidgetType* sub_0000000140688240();   // 0x0000000140688240
void sub_000000014067FCD0(void* pQueue);   // 0x000000014067FCD0
void sub_000000014067FF80(Widget* pOwner);   // 0x000000014067FF80
// iblis: differs the same object under the type this unit uses
void sub_0000000140688CF0(Widget* pScrollBar, float fRatio, bool bManual);   // 0x0000000140688CF0
// iblis: differs the same object under the type this unit uses
void sub_00000001404DF240(void* pArray);   // 0x00000001404DF240
// iblis: differs the same object under the type this unit uses
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
void sub_00000001404DE720(Object_140CC84C0* self, bool focus);   // 0x00000001404DE720
// iblis: differs the same object under the type this unit uses
void sub_00000001404DE670(Object_140CC84C0* pThis);   // 0x00000001404DE670

extern Optional<int> g_0000000141E15BF8;   // 0x0000000141E15BF8
extern Optional<unsigned long long> g_0000000141E15C00;   // 0x0000000141E15C00
extern Optional<int> g_0000000141E15C10;   // 0x0000000141E15C10
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
// iblis: differs the same object under the type this unit uses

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
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)pButton);
    }
    else
    {
        pButton->bDisabled = false;
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)pButton);
    }
}

__forceinline void SetDifficultyFilter(Object_140CC84C0* pThis, int nFilter)
{
    unsigned int nMask = 1;
    for (int i = 0; i < 3; ++i)
    {
        if (pThis->apDifficulty[i])
            sub_000000014067BB50(pThis->apDifficulty[i], (nFilter & nMask) != 0);
        nMask = _rotl(nMask, 1);
    }
}

inline void ClearSelection(Widget* pList)
{
    if (pList->bHasSelection && pList->nSelected != -1)
    {
        pList->nSelected = -1;
        sub_000000014067FF80(pList);
    }
}

// Shows the lobby's list of games: which difficulties the character may join, the filters it had and an empty list.
// 0x00000001404DAA60
void sub_00000001404DAA60(Object_140CC84C0* pThis)
{
    pThis->tSelected = {};
    if (Widget* pLegend = sub_00000001404DEA80())
        sub_0000000140670F90(pLegend, nullptr);
    D2CharacterInfo* pCharacter = sub_00000001404C9460();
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
        Registry_140C062C0* pState = sub_0000000140C062C0();
        if (!pState->nJoinState)
            pState->nJoinState = 2;
        if (g_0000000141E15C00.bHasValue && g_0000000141E15C00.tValue == pCharacter->nId)
        {
            if (g_0000000141E15BF8.bHasValue)
                nFilter = g_0000000141E15BF8.tValue;
            else
                g_0000000141E15BF8.Set(nFilter);
            SetDifficultyFilter(pThis, nFilter);
        }
        else
        {
            g_0000000141E15BF8.Set(nFilter);
            SetDifficultyFilter(pThis, nFilter);
            g_0000000141E15C00.Assign(pCharacter->nId);
        }
        sub_00000001404DE8B0(pThis, g_0000000141E15C10.ValueOr(-1), 0);
    }
    sub_00000001404DEB10(pThis);
    if (pThis->pFilter)
    {
        pThis->pFilter->SetEnabled(pThis->bFilterVisible);
        pThis->pFilter->SetVisible(pThis->bFilterVisible);
    }
    if (Widget* pClose = UI_CastWidget(UI_FindDescendantByName(pThis, "CloseButton"), sub_000000014066C0A0))
    {
        const bool bShow = !(*(bool*)&g_0000000141EBE4B7);
        pClose->SetVisible(bShow);
        pClose->SetEnabled(bShow);
    }
    sub_000000014067FCD0(pThis->pPlayersList);
    ClearSelection(pThis->pGamesList);
    sub_000000014067FCD0(pThis->pGamesList);
    if (Widget* pScroll = UI_CastWidget(UI_FindDescendantByName(pThis, "GamesListScrollBar"), sub_0000000140688240))
        sub_0000000140688CF0(pScroll, 0.0f, true);
    sub_00000001404DF240(pThis->aGames);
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
    sub_000000014066E600(pThis);
    sub_00000001404DE720(pThis, true);
    sub_00000001404DE670(pThis);
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->OnShow();
    }
}
