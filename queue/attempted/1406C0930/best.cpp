// iblis: std:c++17
// The link knew which registers these two leave alone.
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
WidgetType* sub_0000000140666BF0();   // 0x0000000140666BF0
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
struct FriendInfo
{
    char unk0x000[8];
    bool bInGame;                           // 0x008
    char unk0x009[0x5F];
    String_140035890 tLocation;             // 0x068
    char unk0x090[0xF0];
    int nStatus;                            // 0x180
};
struct FriendList
{
    FriendInfo** ppEntries;                 // 0x00
};
struct StatusFrame
{
    int nStatus;                            // 0x00
    int nFrame;                             // 0x04
    char unk0x08[0x10];
};
struct Friends
{
    char unk0x0000[0x15B8];
    FriendList* pFriends;                   // 0x15B8
    FriendList* pRecent;                    // 0x15C0
    StatusFrame aFrames[4];                 // 0x15C8
};
Friends* sub_00000001406ACEE0();   // 0x00000001406ACEE0
struct TextBoxWidget;
void sub_00000001406C19E0(void* pUnused, const FriendInfo* pFriend, TextBoxWidget* pName);   // 0x00000001406C19E0
struct PlacedWidget
{
    char unk0x00[0x70];
    int nX;                                 // 0x70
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
inline void Hide(Widget* pWidget)
{
    pWidget->SetVisible(false);
    pWidget->SetEnabled(false);
}
inline void HidePart(Widget* pRow, const char* szName, WidgetType* (*pfnType)())
{
    if (Widget* pPart = UI_CastWidget(UI_FindDescendantByName(pRow, szName), pfnType))
        Hide(pPart);
}

inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_00000001406770C0();
}
inline StringView LocalizeView(const char* szKey, unsigned long long nLength)
{
    const StringView tKey = { szKey, nLength };
    const char* szText = Localize(tKey);
    return { szText, *szText ? strlen(szText) : 0 };
}
inline StringView GetLocation(const FriendInfo* pFriend)
{
    if (pFriend->tLocation.nSize)
        return { pFriend->tLocation.pData, pFriend->tLocation.nSize };
    if (pFriend->bInGame)
        return { "Diablo II: Resurrected", 22 };
    if (pFriend->nStatus == 3)
        return LocalizeView("OnlineButton", 12);
    if (pFriend->nStatus == 2)
        return LocalizeView("Busy", 4);
    if (pFriend->nStatus == 1)
        return LocalizeView("Away", 4);
    return LocalizeView("Offline", 7);
}
inline void SetText(TextBoxWidget* pTextBox, const StringView& tText)
{
    AssignText(&pTextBox->tText, tText.pData, tText.nSize);
    pTextBox->sub_00000001406770C0();
}
struct ImageWidget
{
    char unk0x00[0x90];
    int nFrame;                             // 0x90
};

// Fills a friends list row with a friend: name, what they are doing and the picture for their status.
// 0x00000001406C0930
void sub_00000001406C0930(void* pThis, void* pRow, int nEntry)
{
    Widget* pRoot = static_cast<Widget*>(pRow);
    const FriendList* pList = sub_00000001406ACEE0()->pFriends;
    if (!pList)
        return;
    const FriendInfo* pFriend = pList->ppEntries[nEntry];
    if (!pFriend)
        return;
    if (Widget* pInfo = UI_FindDescendantByName(pRoot, "InfoContainer"))
        reinterpret_cast<PlacedWidget*>(pInfo)->nX = 0;
    HidePart(pRoot, "PresenceGameIcon", sub_0000000140666BF0);
    // The first argument is never read; its original value isn't known.
    if (Widget* pName = UI_CastWidget(UI_FindDescendantByName(pRoot, "Name"), sub_0000000140675C90))
        sub_00000001406C19E0(nullptr, pFriend, reinterpret_cast<TextBoxWidget*>(pName));
    if (Widget* pLocation = UI_CastWidget(UI_FindDescendantByName(pRoot, "Location"), sub_0000000140675C90))
    {
        pLocation->SetVisible(true);
        pLocation->SetEnabled(true);
        SetText(reinterpret_cast<TextBoxWidget*>(pLocation), GetLocation(pFriend));
    }
    if (Widget* pImage = UI_CastWidget(UI_FindDescendantByName(pRoot, "OnlineStatusImage"), sub_000000014066BE80))
    {
        pImage->SetVisible(true);
        pImage->SetEnabled(true);
        for (const StatusFrame& tFrame : sub_00000001406ACEE0()->aFrames)
        {
            if (pFriend->nStatus == tFrame.nStatus)
                reinterpret_cast<ImageWidget*>(pImage)->nFrame = tFrame.nFrame;
        }
    }
    HidePart(pRoot, "AcceptInvite", sub_000000014066C0A0);
    HidePart(pRoot, "RejectInvite", sub_000000014066C0A0);
}
