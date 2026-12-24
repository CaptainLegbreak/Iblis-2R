// The empty loops in this unit are not original: they leave no code and only settle the order of instructions.
// iblis: std:c++17
// The link knew which registers these two leave alone.
#include "D2R/Allocator.h"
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// non-original name: assigns the text to the string at pString.
__forceinline void AssignText(void* pString, const char* pText, unsigned long long nLength)
{
    static_cast<String_1400357E0*>(pString)->assign(pText, nLength);
}
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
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
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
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
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Event_1401EF7C0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct D2CharacterInfo
{
    char unk0x000[0x122];
    unsigned short wSaveFlags;              // 0x122
    unsigned char nLevel;                   // 0x124
};
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the same object under the type this unit uses
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Panel_140620140
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};
Panel_140620140* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
// iblis: differs the same object under the type this unit uses
extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs a count of 64 bits here
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs a count of 64 bits here
bool sub_000000014007D670();   // 0x000000014007D670
struct Registry_140B8B7B0
{
    char unk0x000000[0x516410];
    bool b516410;                          // 0x516410
    char unk0x516411[7];
    bool b516418;                           // 0x516418
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Point
{
    int nX;
    int nY;
};
struct Button_140484A20
{
    char unk0x000[0x70];
    Point tPosition;                        // 0x070
    char unk0x078[0x378];
    bool bAlone;                            // 0x3F0
    char unk0x3F1[0x327];
    TextBoxWidget tLabel;                   // 0x718

};
struct Panel_140486530
{
    char unk0x000[0x178];
    Widget* pJoin;                          // 0x178
    Widget* pLobby;                         // 0x180
    char unk0x188[0x104];
    Point aPositions[2];                    // 0x28C
};
void sub_0000000140487F60(Panel_140486530* pThis, bool bEnable);   // 0x0000000140487F60
struct Holder_140160500;
struct Entry_140160500;
void sub_0000000140160500(Holder_140160500* pHolder, Entry_140160500* pSource);   // 0x0000000140160500

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

__forceinline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
inline bool UI_IsPanelOpen(const char* szName)
{
    if (!g_0000000141E076A8)
        return false;
    Panel_140620140* pPanel = sub_0000000140620140(g_0000000141E076A8, szName);
    return pPanel && pPanel->bOpen;
}
inline void SetPosition(Widget* pWidget, Point tPosition)
{
    reinterpret_cast<Button_140484A20*>(pWidget)->tPosition.nX = tPosition.nX;
    reinterpret_cast<Button_140484A20*>(pWidget)->tPosition.nY = tPosition.nY;
}
inline bool IsJoining()
{
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    return !pRegistry->b516418 && pRegistry->b516410;
}
inline bool CanPlay(const D2CharacterInfo* pCharacter)
{
    return pCharacter->nLevel < 3 || (pCharacter->nLevel == 3 && sub_000000014007D670());
}
__forceinline void SetLabel(Widget* pButton, StringView tKey)
{
    struct { Button_140484A20* p; } tButton = { reinterpret_cast<Button_140484A20*>(pButton) };
    Button_140484A20*& pLabeled = tButton.p;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: only settles the registers and the order of the stores
    const char* szText = sub_0000000140477D70(&tKey);
    AssignText(&pLabeled->tLabel.tText, szText, *szText ? strlen(szText) : 0);
    pLabeled->tLabel.sub_0000000140607800();
}
__forceinline void SetMessage(Widget* pButton, unsigned long long nManager, unsigned long long nEvent)
{
    Event_1401EF7C0 tEvent;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: only settles the registers and the order of the stores
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_0000000140160500(reinterpret_cast<Holder_140160500*>(pButton), reinterpret_cast<Entry_140160500*>(&tEvent));
    if (tEvent.pData)
        reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(tEvent.pData);
}

// Sets up the main menu's play and lobby buttons for playing alone, online, or joining a game.
// 0x0000000140484A20
void sub_0000000140484A20(Panel_140486530* pThis)
{
    const bool bOnline = g_0000000141C814A4 == 1;
    const bool b516410 = IsJoining();
    const bool bTwoButtons = bOnline || b516410;
    bool bCanPlay = true;
    if (pThis->pJoin)
    {
        if (b516410)
        {
            if (!UI_IsPanelOpen("BlockingPanel"))
                SetLabel(pThis->pJoin, { "strbuttonjoingame", 17 });
        }
        else
            SetLabel(pThis->pJoin, { "PlayButton", 10 });
        SetPosition(pThis->pJoin, pThis->aPositions[bTwoButtons ? 0 : 1]);
        D2CharacterInfo* pCharacter = sub_000000014047D030();
        if (!pCharacter || !pCharacter->nLevel || !(bOnline ? g_0000000141D26560 : g_0000000141D265A0))
            bCanPlay = false;
        if (!bOnline && b516410)
            bCanPlay = false;
        else if (bCanPlay && pCharacter)
            bCanPlay = CanPlay(pCharacter);
        sub_0000000140487F60(pThis, bCanPlay);
        if (pThis->pLobby)
            reinterpret_cast<Button_140484A20*>(pThis->pJoin)->bAlone = !reinterpret_cast<Panel_140620140*>(pThis->pLobby)->bOpen;
    }
    if (pThis->pLobby)
    {
        pThis->pLobby->SetVisible(bTwoButtons);
        pThis->pLobby->SetEnabled(bTwoButtons);
        if (b516410)
        {
            if (!UI_IsPanelOpen("BlockingPanel"))
            {
                SetLabel(pThis->pLobby, { "ControllerPromptCancelJoin", 26 });
                const unsigned long long nEvent = sub_000000014005FAB0("ancelJoin", 0xaf63fe4c86022652ull);
                const unsigned long long nManager = sub_000000014005FAB0("ainMenuHD", 0xaf64004c860229b8ull);
                SetMessage(pThis->pLobby, nManager, nEvent);
            }
        }
        else if (bOnline)
        {
            SetLabel(pThis->pLobby, { "LobbyButton", 11 });
            const unsigned long long nEvent = sub_000000014005FAB0("oLobby", 0xaf64094c86023903ull);
            const unsigned long long nManager = sub_000000014005FAB0("rontEndNavigation", 0xaf63fb4c86022139ull);
            SetMessage(pThis->pLobby, nManager, nEvent);
        }
        if ((sub_000000014047D030() || b516410) && bCanPlay)
            SetDisabled(pThis->pLobby, false);
        else
            SetDisabled(pThis->pLobby, true);
    }
    if (Widget* pDivider = UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "Divider"))
    {
        pDivider->SetVisible(bTwoButtons);
        pDivider->SetEnabled(bTwoButtons);
    }
}
