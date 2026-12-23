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
    const char* szName;                     // 0x008
    char unk0x10[0x40];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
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
};
struct D2CharacterInfo
{
    char unk0x000[0x122];
    unsigned short wSaveFlags;              // 0x122
    unsigned char nLevel;                   // 0x124
};
D2CharacterInfo* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the same object under the type this unit uses
void sub_000000014067BB50(Widget* pObject, unsigned char nMode);   // 0x000000014067BB50
// iblis: differs the same object under the type this unit uses
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
extern void* g_00000001419F0968;   // 0x00000001419F0968
struct Color
{
    float r, g, b, a;
};
struct Entry_1404EC460
{
    int nId;                                // 0x00
    int nLevel;                             // 0x04
    unsigned short wName;                   // 0x08
};
struct EntryList_1404EC460
{
    Entry_1404EC460* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    unsigned long long nCapacity;           // 0x10
};
extern EntryList_1404EC460 g_0000000141E15C20[9];   // 0x0000000141E15C20
struct Quest_140CB8070
{
    char unk0x00[8];
    const unsigned short* pNames;           // 0x08
    int nLevel;                             // 0x10
    int nId;                                // 0x14
};
extern const Quest_140CB8070 g_0000000141621E30[0x29];   // 0x0000000141621E30
struct QuestTab
{
    char unk0x000[0x7D4];
    Color tColor;                           // 0x7D4
    char unk0x7E4[0x178];
    Color tDisabledColor;                   // 0x95C
};
struct QuestToggle
{
    char unk0x000[0x90];
    unsigned long long nTooltip;            // 0x090
    char unk0x098[0x4C0];
    Event_140233DF0 tMessage;               // 0x558
    char unk0x578[0x468];
    String_140035890 tTitle;                // 0x9E0
};
struct Panel_1404ECD00
{
    char unk0x000[0x388];
    int nTab;                               // 0x388
    char unk0x38C[8];
    Color tDisabledColor;                   // 0x394
    char unk0x3A4[0x10];
    Color tColor;                           // 0x3B4
    char unk0x3C4[0x1C];
    Widget* apTabs[9];                      // 0x3E0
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

inline const Quest_140CB8070* QUESTS_GetRecord(int nId)
{
    if (nId < 0x29 && g_0000000141621E30[nId].nId == nId)
        return &g_0000000141621E30[nId];
    return nullptr;
}
inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
inline Widget* FindChild(Widget* pWidget, const char* szName)
{
    Widget** ppChild = pWidget->ppChildren;
    Widget** ppEnd = ppChild + pWidget->nChildren;
    for (; ppChild != ppEnd; ++ppChild)
    {
        Widget* pChild = *ppChild;
        if (IsSameName(pChild->szName, szName))
            return pChild;
    }
    return nullptr;
}
inline Widget* GetChild(Widget* pWidget, int nChild, unsigned long long nCount)
{
    if (nChild < 0 || static_cast<unsigned int>(nChild) >= nCount)
        return nullptr;
    return pWidget->ppChildren[nChild];
}
inline Widget* GetChild(Widget* pWidget, int nChild)
{
    if (nChild < 0 || static_cast<unsigned int>(nChild) >= pWidget->nChildren)
        return nullptr;
    return pWidget->ppChildren[nChild];
}
inline void MoveMessage(Event_140233DF0* pTo, Event_140233DF0* pFrom)
{
    pTo->nManager = pFrom->nManager;
    pTo->nEvent = pFrom->nEvent;
    void* pOld = pTo->pData;
    pTo->pData = pFrom->pData;
    if (pOld)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pOld);
    pTo->bFlag = pFrom->bFlag;
}
inline void SetTitle(QuestToggle* pToggle, const String_140035890& tText)
{
    AssignText(&pToggle->tTitle, tText.pData, tText.nSize);
}

inline QuestToggle* AsToggle(Widget* pButton)
{
    return reinterpret_cast<QuestToggle*>(pButton);
}
// A hash handed on through a small class (non-original: it settles the registers as the original has them).
__forceinline unsigned long long ValueOf(unsigned long long nHash)
{
    struct { unsigned long long n; } tHash;
    tHash.n = nHash;
    const unsigned long long& nResult = tHash.n;
    return nResult;
}

// Fills the quest tabs of the game finder: which tab is open, and every quest's button with what it selects and its name.
// 0x00000001404ECD00
void sub_00000001404ECD00(Panel_1404ECD00* pThis)
{
    D2CharacterInfo* pCharacter = sub_00000001404C9460();
    const bool bNew = pCharacter && pCharacter->nLevel == 1;
    for (int i = 0; i < 9; ++i)
    {
        Widget* pTab = pThis->apTabs[i];
        if (!pTab)
            continue;
        sub_000000014067BB50(pTab, 0);
        QuestTab* pColors = reinterpret_cast<QuestTab*>(pTab);
        Color tNew;
        if (bNew && i == 5)
        {
            SetDisabled(pTab, true);
            pColors->tDisabledColor = pThis->tDisabledColor;
            tNew = pThis->tDisabledColor;
        }
        else
        {
            SetDisabled(pTab, false);
            tNew = pThis->tColor;
        }
        QuestTab* pColorsCopy = pColors;
        QuestTab*& pTarget = pColorsCopy;
        pTarget->tColor = tNew;
        Widget* pFound = FindChild(pTab, "Container");
        Widget*& pContainer = pFound;
        if (!pContainer)
            continue;
        pContainer->SetVisible(i == pThis->nTab);
        pContainer->SetEnabled(i == pThis->nTab);
        unsigned long long nCount = pContainer->nChildren;
        int k = 0;
        int j = k;
        if (nCount)
        {
            long long nAt = 0;
            do
            {
            Widget* pButton = UI_CastWidget(GetChild(pContainer, static_cast<int>(nAt), nCount), sub_000000014067B4F0);
            if (pButton)
            {
            {
                const unsigned long long nEvent = sub_00000001400649B0("electQuest", 0xaf640e4c86024182ull);
                const unsigned long long nManager = sub_00000001400649B0("ameFinder", 0xaf63fa4c86021f86ull);
                Event_140233DF0 tEvent;
                tEvent.pData = nullptr;
                tEvent.nManager = nManager;
                tEvent.nEvent = nEvent;
                tEvent.bFlag = false;
                sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &j, 4);
                QuestToggle* pCopy = AsToggle(pButton);
                QuestToggle*& pTarget = pCopy;
                pTarget->tMessage.nManager = tEvent.nManager;
                pTarget->tMessage.nEvent = ValueOf(tEvent.nEvent);
                void* pOld = pTarget->tMessage.pData;
                pTarget->tMessage.pData = tEvent.pData;
                if (pOld)
                    reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pOld);
                pTarget->tMessage.bFlag = tEvent.bFlag;
            }
            sub_000000014067BB50(pButton, 0);
            k = j;
            const Entry_1404EC460 tEntry = g_0000000141E15C20[i].pEntries[k];
            unsigned short wName = tEntry.wName;
            if (wName == 0xE8D && tEntry.nId != 42)
                wName = QUESTS_GetRecord(tEntry.nId)->pNames[0];
            if (wName != 0xE8D && !AsToggle(pButton)->nTooltip)
                SetTitle(AsToggle(pButton), String_140035890(static_cast<const char*>(sub_00000001404C3B50(wName, g_00000001419F0968))));
            if (bNew && tEntry.nLevel == 0x37)
                SetDisabled(pButton, true);
            else
                SetDisabled(pButton, false);
            }
                nCount = pContainer->nChildren;
                ++k;
                nAt = k;
                j = k;
            } while (static_cast<unsigned long long>(nAt) < nCount);
        }
    }
}
