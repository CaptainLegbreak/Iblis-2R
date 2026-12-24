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

    explicit StringView(const char* p)
    {
        pData = p;
        const unsigned long long nLength = *p ? strlen(p) : 0;
        nSize = nLength;
    }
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
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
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
void sub_000000014060C1B0(Widget* pObject, unsigned char nMode);   // 0x000000014060C1B0
// iblis: differs the same object under the type this unit uses
struct List_140651CA0
{
    char unk0x00[8];
    int nCount;                             // 0x08
};
struct Friends_140651CA0
{
    List_140651CA0* pFriends;               // 0x0000
    char unk0x0008[8];
    int nInvitations;                       // 0x0010
    char unk0x0014[0x14];
    int nGameInvitations;                   // 0x0028
    char unk0x002C[0x13B8 - 0x2C];
    List_140651CA0* pRecent;                // 0x15B8
    List_140651CA0* pBlocked;               // 0x15C0
};
Friends_140651CA0* sub_000000014063D720();   // 0x000000014063D720
// iblis: differs the same object under the type this unit uses
struct MessageButton_140651CA0
{
    char unk0x000[0x558];
    unsigned long long nManager;            // 0x558
    unsigned long long nEvent;              // 0x560
    void* pData;                            // 0x568
    bool bFlag;                             // 0x570
    char unk0x571[9];
    bool bDisabled;                         // 0x57A
};
struct Panel_140651CA0
{
    char unk0x000[0x288];
    bool bFriends;                          // 0x288
    bool bInvitations;                      // 0x289
    bool bGameInvitations;                  // 0x28A
    bool bRecent;                           // 0x28B
    bool bBlocked;                          // 0x28C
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
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

inline bool HasAny(const List_140651CA0* pList)
{
    return pList ? pList->nCount > 0 : false;
}
inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}

// Sets up the button that folds one of the friends list's parts: its title, what it sends, and whether it is open.
// 0x0000000140651CA0
void sub_0000000140651CA0(Panel_140651CA0* pThis, MessageButton_140651CA0* pButton, int nPart)
{
    struct Hash { unsigned long long nValue; };
    struct Flag { bool bValue; };
    bool bOpen = false;
    const char* szTitle = nullptr;
    Hash tManager;
    tManager.nValue = 0;
    unsigned long long& nManager = tManager.nValue;
    Hash tEvent;
    tEvent.nValue = 0;
    unsigned long long& nEvent = tEvent.nValue;
    bool bAny = true;
    switch (nPart)
    {
    case 0:
        bAny = HasAny(sub_000000014063D720()->pFriends);
        bOpen = bAny ? pThis->bFriends : false;
        pThis->bFriends = bOpen;
        szTitle = "FriendsDropdownTitle";
        nManager = sub_000000014005FAB0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_000000014005FAB0("oggleFriendsList", 0xaf64094c86023903ull);
        break;
    case 1:
        bAny = sub_000000014063D720()->nInvitations > 0;
        bOpen = bAny ? pThis->bInvitations : false;
        pThis->bInvitations = bOpen;
        szTitle = "InvitationsDropdownTitle";
        nManager = sub_000000014005FAB0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_000000014005FAB0("oggleInviteList", 0xaf64094c86023903ull);
        break;
    case 2:
        bAny = sub_000000014063D720()->nGameInvitations > 0;
        bOpen = bAny ? pThis->bGameInvitations : false;
        pThis->bGameInvitations = bOpen;
        szTitle = "GameInvitationsDropdownTitle";
        nManager = sub_000000014005FAB0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_000000014005FAB0("oggleGameInviteList", 0xaf64094c86023903ull);
        break;
    case 3:
        bAny = HasAny(sub_000000014063D720()->pRecent);
        bOpen = bAny ? pThis->bRecent : false;
        pThis->bRecent = bOpen;
        szTitle = "RecentlyPlayedWith";
        nManager = sub_000000014005FAB0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_000000014005FAB0("oggleRecentlyPlayedWithList", 0xaf64094c86023903ull);
        break;
    case 4:
        bAny = HasAny(sub_000000014063D720()->pBlocked);
        bOpen = bAny ? pThis->bBlocked : false;
        pThis->bBlocked = bOpen;
        szTitle = "Blocked";
        nManager = sub_000000014005FAB0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_000000014005FAB0("oggleBlockedList", 0xaf64094c86023903ull);
        break;
    }
    Widget* pTitle = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(pButton), "ToggleButtonText"), sub_00000001406063D0);
    if (szTitle && pTitle)
    {
        SetText(reinterpret_cast<TextBoxWidget*>(pTitle), Localize(StringView(szTitle)));
    }
    sub_000000014060C1B0(reinterpret_cast<Widget*>(pButton), bOpen);
    MessageButton_140651CA0* pCopy = pButton;
    MessageButton_140651CA0*& pTarget = pCopy;
    pTarget->nManager = nManager;
    pTarget->nEvent = nEvent;
    void* pOld = pTarget->pData;
    pTarget->pData = nullptr;
    if (pOld)
        reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(pOld);
    pButton->bFlag = true;
    if (bAny)
        SetDisabled(reinterpret_cast<Widget*>(pButton), false);
    else
        SetDisabled(reinterpret_cast<Widget*>(pButton), true);
}
