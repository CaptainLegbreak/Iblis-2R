// iblis: std:c++17
// The link knew which registers these two leave alone.
#include "D2R/Allocator.h"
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
    virtual void Open();                    // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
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
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Event_140233DF0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    __forceinline Event_140233DF0(unsigned long long nNewManager, unsigned long long nNewEvent) : nManager(nNewManager), nEvent(nNewEvent), pData(nullptr), bFlag(true) {}
    __forceinline Event_140233DF0(unsigned long long nNewManager, unsigned long long nNewEvent, int) : pData(nullptr), bFlag(true) { nManager = nNewManager; nEvent = nNewEvent; }
};
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
void sub_000000014067BB50(Widget* pObject, unsigned char nMode);   // 0x000000014067BB50
// iblis: differs the same object under the type this unit uses
struct Registry
{
    bool bEnabled;                          // 0x00
    Widget* pActive;                        // 0x08
    Widget* pRelated;                       // 0x10
};
struct PanelGroup
{
    char unk0x000[0x180];
    Registry tFocus;                        // 0x180
    Widget* pScreen;                        // 0x198
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140233DF0* pMessage);
    char unk0x08[0xC8];
    PanelGroup* pGroup;                     // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Map;
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_0000000141D706B0;   // 0x0000000141D706B0
unsigned char sub_0000000140D4F460(const Map* m);   // 0x0000000140D4F460
// iblis: differs the setting is a number here
bool sub_000000014008C7B0();   // 0x000000014008C7B0
struct Registry_140C062C0
{
    char unk0x000000[0x516448];
    long long nSeason;                      // 0x516448
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct ToggleWidget
{
    char unk0x000[0xA88];
    bool bOn;                               // 0xA88
};
// A choice of two buttons.
struct Owner_140D4F390
{
    char unk0x00[8];
    Widget* pFirst;                         // 0x08
    Widget* pSecond;                        // 0x10
    const char* szReason;                   // 0x18
    char unk0x20[0x20];
    bool bFirst;                            // 0x40
    bool bSecondAllowed;                    // 0x41
    char unk0x42[6];

    __forceinline void AllowSecond(bool bAllow);
};
void sub_0000000140D4F390(Owner_140D4F390* pOwner);   // 0x0000000140D4F390
struct Screen_140D4ED70
{
    void ShowHeader(bool bShow);   // 0x0000000140D4ED70
};
struct Screen_140D4E1B0
{
    char unk0x000[0x58];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0xF8];
    Widget* pFocused;                       // 0x160
    char unk0x168[0x20];
    Owner_140D4F390 aChoices[3];            // 0x188
    bool bOffline;                          // 0x260
};
void sub_0000000140D4EEC0(Screen_140D4E1B0* pThis, bool bOffline);   // 0x0000000140D4EEC0
Widget* sub_000000014066E520(Screen_140D4E1B0* pThis);   // 0x000000014066E520
// iblis: differs the same object under the type this unit uses
void sub_000000014065D670(Registry* p, Widget* active, Widget* related);   // 0x000000014065D670

__forceinline void Owner_140D4F390::AllowSecond(bool bAllow)
{
    if (!bFirst && !bAllow)
        return;
    bSecondAllowed = bAllow;
    if (bAllow)
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pSecond));
    else
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pSecond));
}
inline void SendTo(UI* pManager, Event_140233DF0* pMessage)
{
    if (pManager)
        pManager->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pMessage->pData);
}
inline void Send(Event_140233DF0* pMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pMessage->pData);
}
inline long long GetSeason()
{
    const long long nSeason = sub_0000000140C062C0()->nSeason;
    return nSeason != -1 ? nSeason : 0;
}

// Opens the character's options with what the game mode allows, or skips them where there is nothing to choose.
// 0x0000000140D4E1B0
void sub_0000000140D4E1B0(Screen_140D4E1B0* pThis)
{
    if (g_0000000141D706B0 != 1)
    {
        pThis->aChoices[0].AllowSecond(false);
        pThis->aChoices[0].szReason = "CharacterCreateLadderDisabled";
    }
    else if (GetSeason() == 0)
    {
        pThis->aChoices[0].AllowSecond(false);
        pThis->aChoices[0].szReason = "D2CommandsLadderNoSeason";
    }
    else
        pThis->aChoices[0].AllowSecond(true);
    const unsigned char nClass = sub_0000000140D4F460(static_cast<const Map*>(g_0000000141EF6918));
    pThis->aChoices[2].AllowSecond(nClass != 5 && nClass != 6);
    const bool bOnline = sub_000000014008C7B0();
    pThis->bOffline = !bOnline;
    if (!bOnline && nClass == 7)
    {
        const unsigned long long nClose = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        const unsigned long long nPanels = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_140233DF0 tClose(nPanels, nClose, 0);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tClose), "CharacterOptionsPanel", sizeof("CharacterOptionsPanel"));
        tClose.bFlag = true;
        Send(&tClose);
        UI* pManager = g_0000000141EF6910;
        const unsigned long long nConfirm = sub_00000001400649B0("oConsoleClassConfirm", 0xaf64094c86023903ull);
        const unsigned long long nCreate = sub_00000001400649B0("onsoleCharacterCreate", 0xaf63fe4c86022652ull);
        Event_140233DF0 tNext(nCreate, nConfirm, 0);
        SendTo(pManager, &tNext);
    }
    for (int i = 0; i < 3; ++i)
    {
        sub_000000014067BB50(pThis->aChoices[i].pFirst, pThis->aChoices[i].bFirst);
        sub_000000014067BB50(pThis->aChoices[i].pSecond, !reinterpret_cast<ToggleWidget*>(pThis->aChoices[i].pFirst)->bOn);
        Widget* pChosen = pThis->aChoices[i].bFirst ? pThis->aChoices[i].pFirst : pThis->aChoices[i].pSecond;
        pChosen->OnClick(pChosen->nAction);
        sub_0000000140D4F390(&pThis->aChoices[i]);
    }
    reinterpret_cast<Screen_140D4ED70*>(pThis)->ShowHeader(false);
    sub_0000000140D4EEC0(pThis, pThis->bOffline);
    PanelGroup* pGroup = g_0000000141EF6910->pGroup;
    pThis->pFocused = pThis->pFocused ? pThis->pFocused : sub_000000014066E520(pThis);
    sub_000000014065D670(&pGroup->tFocus, reinterpret_cast<Widget*>(pThis), pThis->pFocused);
    pGroup->pScreen = reinterpret_cast<Widget*>(pThis);
    Widget* pFocused = sub_000000014066E520(pThis);
    pFocused->OnClick(pFocused->nAction);
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Open();
    }
}
