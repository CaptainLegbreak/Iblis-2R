// The empty loops in this unit are not original: they leave no code and only settle the order of instructions.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// non-original name: assigns the text to the string at pString.
__forceinline void AssignText(void* pString, const char* pText, unsigned long long nLength)
{
    static_cast<String_140035890*>(pString)->assign(pText, nLength);
}
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Event_140233DF0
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
D2CharacterInfo* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the same object under the type this unit uses
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Panel_14068FC60
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};
Panel_14068FC60* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
// iblis: differs the same object under the type this unit uses
extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs a count of 64 bits here
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs a count of 64 bits here
bool sub_000000014008C7B0();   // 0x000000014008C7B0
struct Registry_140C062C0
{
    char unk0x000000[0x516410];
    bool b516410;                          // 0x516410
    char unk0x516411[7];
    bool b516418;                           // 0x516418
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Point
{
    int nX;
    int nY;
};
struct Button_1404D1110
{
    char unk0x000[0x70];
    Point tPosition;                        // 0x070
    char unk0x078[0x378];
    bool bAlone;                            // 0x3F0
    char unk0x3F1[0x327];
    TextBoxWidget tLabel;                   // 0x718

};
struct Panel_1404D2C30
{
    char unk0x000[0x178];
    Widget* pJoin;                          // 0x178
    Widget* pLobby;                         // 0x180
    char unk0x188[0x104];
    Point aPositions[2];                    // 0x28C
};
void sub_00000001404D4680(Panel_1404D2C30* pThis, bool bEnable);   // 0x00000001404D4680
struct Holder_14019B7E0;
struct Entry_14019B7E0;
void sub_000000014019B7E0(Holder_14019B7E0* pHolder, Entry_14019B7E0* pSource);   // 0x000000014019B7E0

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

__forceinline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_00000001406770C0();
}
inline bool UI_IsPanelOpen(const char* szName)
{
    if (!g_0000000141EF6910)
        return false;
    Panel_14068FC60* pPanel = sub_000000014068FC60(g_0000000141EF6910, szName);
    return pPanel && pPanel->bOpen;
}
inline void SetPosition(Widget* pWidget, Point tPosition)
{
    reinterpret_cast<Button_1404D1110*>(pWidget)->tPosition.nX = tPosition.nX;
    reinterpret_cast<Button_1404D1110*>(pWidget)->tPosition.nY = tPosition.nY;
}
inline bool IsJoining()
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    return !pRegistry->b516418 && pRegistry->b516410;
}
inline bool CanPlay(const D2CharacterInfo* pCharacter)
{
    return pCharacter->nLevel < 3 || (pCharacter->nLevel == 3 && sub_000000014008C7B0());
}
__forceinline void SetLabel(Widget* pButton, StringView tKey)
{
    struct { Button_1404D1110* p; } tButton = { reinterpret_cast<Button_1404D1110*>(pButton) };
    Button_1404D1110*& pLabeled = tButton.p;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: only settles the registers and the order of the stores
    const char* szText = sub_00000001404C3C50(&tKey);
    AssignText(&pLabeled->tLabel.tText, szText, *szText ? strlen(szText) : 0);
    pLabeled->tLabel.sub_00000001406770C0();
}
__forceinline void SetMessage(Widget* pButton, unsigned long long nManager, unsigned long long nEvent)
{
    Event_140233DF0 tEvent;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: only settles the registers and the order of the stores
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_000000014019B7E0(reinterpret_cast<Holder_14019B7E0*>(pButton), reinterpret_cast<Entry_14019B7E0*>(&tEvent));
    if (tEvent.pData)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(tEvent.pData);
}

// Sets up the main menu's play and lobby buttons for playing alone, online, or joining a game.
// 0x00000001404D1110
void sub_00000001404D1110(Panel_1404D2C30* pThis)
{
    const bool bOnline = g_0000000141D706B0 == 1;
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
        D2CharacterInfo* pCharacter = sub_00000001404C9460();
        if (!pCharacter || !pCharacter->nLevel || !(bOnline ? g_0000000141E157E0 : g_0000000141E15820))
            bCanPlay = false;
        if (!bOnline && b516410)
            bCanPlay = false;
        else if (bCanPlay && pCharacter)
            bCanPlay = CanPlay(pCharacter);
        sub_00000001404D4680(pThis, bCanPlay);
        if (pThis->pLobby)
            reinterpret_cast<Button_1404D1110*>(pThis->pJoin)->bAlone = !reinterpret_cast<Panel_14068FC60*>(pThis->pLobby)->bOpen;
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
                const unsigned long long nEvent = sub_00000001400649B0("ancelJoin", 0xaf63fe4c86022652ull);
                const unsigned long long nManager = sub_00000001400649B0("ainMenuHD", 0xaf64004c860229b8ull);
                SetMessage(pThis->pLobby, nManager, nEvent);
            }
        }
        else if (bOnline)
        {
            SetLabel(pThis->pLobby, { "LobbyButton", 11 });
            const unsigned long long nEvent = sub_00000001400649B0("oLobby", 0xaf64094c86023903ull);
            const unsigned long long nManager = sub_00000001400649B0("rontEndNavigation", 0xaf63fb4c86022139ull);
            SetMessage(pThis->pLobby, nManager, nEvent);
        }
        if ((sub_00000001404C9460() || b516410) && bCanPlay)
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
