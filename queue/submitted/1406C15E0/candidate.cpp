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

    explicit StringView(const char* p)
    {
        pData = p;
        const unsigned long long nLength = *p ? strlen(p) : 0;
        nSize = nLength;
    }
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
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
void sub_000000014067BB50(Widget* pObject, unsigned char nMode);   // 0x000000014067BB50
// iblis: differs the same object under the type this unit uses
struct List_1406C15E0
{
    char unk0x00[8];
    int nCount;                             // 0x08
};
struct Friends_1406C15E0
{
    List_1406C15E0* pFriends;               // 0x0000
    char unk0x0008[8];
    int nInvitations;                       // 0x0010
    char unk0x0014[0x14];
    int nGameInvitations;                   // 0x0028
    char unk0x002C[0x15B8 - 0x2C];
    List_1406C15E0* pRecent;                // 0x15B8
    List_1406C15E0* pBlocked;               // 0x15C0
};
Friends_1406C15E0* sub_00000001406ACEE0();   // 0x00000001406ACEE0
// iblis: differs the same object under the type this unit uses
struct MessageButton_1406C15E0
{
    char unk0x000[0x558];
    unsigned long long nManager;            // 0x558
    unsigned long long nEvent;              // 0x560
    void* pData;                            // 0x568
    bool bFlag;                             // 0x570
    char unk0x571[9];
    bool bDisabled;                         // 0x57A
};
struct Panel_1406C15E0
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
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

inline bool HasAny(const List_1406C15E0* pList)
{
    return pList ? pList->nCount > 0 : false;
}
inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_00000001406770C0();
}

// Sets up the button that folds one of the friends list's parts: its title, what it sends, and whether it is open.
// 0x00000001406C15E0
void sub_00000001406C15E0(Panel_1406C15E0* pThis, MessageButton_1406C15E0* pButton, int nPart)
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
        bAny = HasAny(sub_00000001406ACEE0()->pFriends);
        bOpen = bAny ? pThis->bFriends : false;
        pThis->bFriends = bOpen;
        szTitle = "FriendsDropdownTitle";
        nManager = sub_00000001400649B0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_00000001400649B0("oggleFriendsList", 0xaf64094c86023903ull);
        break;
    case 1:
        bAny = sub_00000001406ACEE0()->nInvitations > 0;
        bOpen = bAny ? pThis->bInvitations : false;
        pThis->bInvitations = bOpen;
        szTitle = "InvitationsDropdownTitle";
        nManager = sub_00000001400649B0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_00000001400649B0("oggleInviteList", 0xaf64094c86023903ull);
        break;
    case 2:
        bAny = sub_00000001406ACEE0()->nGameInvitations > 0;
        bOpen = bAny ? pThis->bGameInvitations : false;
        pThis->bGameInvitations = bOpen;
        szTitle = "GameInvitationsDropdownTitle";
        nManager = sub_00000001400649B0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_00000001400649B0("oggleGameInviteList", 0xaf64094c86023903ull);
        break;
    case 3:
        bAny = HasAny(sub_00000001406ACEE0()->pRecent);
        bOpen = bAny ? pThis->bRecent : false;
        pThis->bRecent = bOpen;
        szTitle = "RecentlyPlayedWith";
        nManager = sub_00000001400649B0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_00000001400649B0("oggleRecentlyPlayedWithList", 0xaf64094c86023903ull);
        break;
    case 4:
        bAny = HasAny(sub_00000001406ACEE0()->pBlocked);
        bOpen = bAny ? pThis->bBlocked : false;
        pThis->bBlocked = bOpen;
        szTitle = "Blocked";
        nManager = sub_00000001400649B0("riendsListMessage", 0xaf63fb4c86022139ull);
        nEvent = sub_00000001400649B0("oggleBlockedList", 0xaf64094c86023903ull);
        break;
    }
    Widget* pTitle = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(pButton), "ToggleButtonText"), sub_0000000140675C90);
    if (szTitle && pTitle)
    {
        SetText(reinterpret_cast<TextBoxWidget*>(pTitle), Localize(StringView(szTitle)));
    }
    sub_000000014067BB50(reinterpret_cast<Widget*>(pButton), bOpen);
    MessageButton_1406C15E0* pCopy = pButton;
    MessageButton_1406C15E0*& pTarget = pCopy;
    pTarget->nManager = nManager;
    pTarget->nEvent = nEvent;
    void* pOld = pTarget->pData;
    pTarget->pData = nullptr;
    if (pOld)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pOld);
    pButton->bFlag = true;
    if (bAny)
        SetDisabled(reinterpret_cast<Widget*>(pButton), false);
    else
        SetDisabled(reinterpret_cast<Widget*>(pButton), true);
}
