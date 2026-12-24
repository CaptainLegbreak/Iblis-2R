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
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
    virtual void Refresh();                 // +0x08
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
    const char* szName;                     // 0x008
    char unk0x10[0x40];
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
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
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
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x1A];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;   // 0x00000001405F8000
};
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct D2UnitStrc
{
    char unk0x000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140163200(int nUnused, int nTab);   // 0x0000000140163200
struct Owner;
Widget* sub_0000000140163140(Owner* self, int id);   // 0x0000000140163140
Widget* sub_00000001405F7B30(Widget* pContext, Widget* pSource, const char* szName);   // 0x00000001405F7B30
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
extern void* g_00000001419018F8;   // 0x00000001419018F8
struct Record14029FB60
{
    char unk0x000[0x105];
    char szName[1];                         // 0x105
};
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
struct Waypoint_140161FD0
{
    int nLevelId;                           // 0x00
    bool bKnown;                            // 0x04
};
extern Waypoint_140161FD0 g_0000000141C813F0[];   // 0x0000000141C813F0
extern int g_0000000141C813E4;   // 0x0000000141C813E4
struct WaypointButton
{
    char unk0x000[0x338];
    String_1400357E0 tUp;                   // 0x338
    char unk0x360[8];
    String_1400357E0 tDown;                 // 0x368
    char unk0x390[0x1C8];
    Event_1401EF7C0 tMessage;               // 0x558
    char unk0x578[0x1A0];
    TextBoxWidget tLabel;                   // 0x718
    char unk0x7C8[0x2C];
    int nAlign;                             // 0x7F4
};
struct Tabs_140162960
{
    char unk0x000[0x558];
    int nTabs;                              // 0x558
};
struct Panel_140162380
{
    char unk0x000[0x90];
    String_1400357E0 aFirst[5];             // 0x090
    int nFirst;                             // 0x158
    char unk0x15C[0x14];
    Tabs_140162960* pTabs;                  // 0x170
    int nStep;                              // 0x178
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
inline Widget* GetChild(Widget* pWidget, int nChild)
{
    if (nChild < 0 || static_cast<unsigned int>(nChild) >= pWidget->nChildren)
        return nullptr;
    return pWidget->ppChildren[nChild];
}
inline void MoveMessage(Event_1401EF7C0* pTo, Event_1401EF7C0* pFrom)
{
    pTo->nManager = pFrom->nManager;
    pTo->nEvent = pFrom->nEvent;
    void* pOld = pTo->pData;
    pTo->pData = pFrom->pData;
    if (pOld)
        reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(pOld);
    pTo->bFlag = pFrom->bFlag;
}

inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    sub_00000001400648B0(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
inline unsigned char GetVersion()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        D2UnitStrc* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (!pUnit)
            return 0;
        return pUnit->nVersion;
    }
    return g_0000000141C78ABF;
}
inline D2UIRectStrc GetRect(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}
inline void Assign(String_1400357E0* pString, const char* szText)
{
    sub_00000001400648B0(pString, szText, *szText ? strlen(szText) : 0);
}
inline const char* GetLevelName(unsigned char nVersion, int nLevelId)
{
    Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (pRecord)
        return Localize({ pRecord->szName, pRecord->szName[0] ? strlen(pRecord->szName) : 0 });
    return static_cast<const char*>(sub_0000000140477C70(0x150D, g_00000001419018F8));
}

// Makes the waypoint panel's buttons, a tab for every act, and links them for the controller.
// 0x0000000140162380
void sub_0000000140162380(Panel_140162380* pThis)
{
    const unsigned char nVersion = GetVersion();
    Widget* pTemplate = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "UnselectableButtonTemplate"), sub_00000001405FC760);
    for (int i = 0; i < pThis->pTabs->nTabs; ++i)
    {
        sub_0000000140163200(i, i);
        Widget* pTab = sub_0000000140163140(reinterpret_cast<Owner*>(pThis), i);
        int j = 0;
        for (int k = 0; k < g_0000000141C813E4; j = ++k)
        {
            const unsigned long long nEvent = sub_000000014005FAB0("electWaypoint", 0xaf640e4c86024182ull);
            const unsigned long long nManager = sub_000000014005FAB0("aypoints", 0xaf640a4c86023ab6ull);
            Event_1401EF7C0 tEvent;
            tEvent.pData = nullptr;
            tEvent.nManager = nManager;
            tEvent.nEvent = nEvent;
            tEvent.bFlag = false;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &j, 4);
            k = j;
            String_1400357E0 tName;
            sub_0000000140084AD0(&tName, "Act%d Button%d", i + 1, k);
            Widget* pButton = sub_00000001405F7B30(pTab, pTemplate, tName.pData);
            WaypointButton* pParts = reinterpret_cast<WaypointButton*>(pButton);
            pButton->bDisabled = true;
            Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
            Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
            D2UIWidgetStrc* pPlaced = reinterpret_cast<D2UIWidgetStrc*>(pButton);
            pPlaced->tRect.tPosition.nY = GetRect(pPlaced).tPosition.nY + k * pThis->nStep;
            MoveMessage(&pParts->tMessage, &tEvent);
            pButton->Refresh();
            SetText(&pParts->tLabel, GetLevelName(nVersion, g_0000000141C813F0[k].nLevelId));
            pParts->nAlign = 0;
        }
    }
    if (!g_0000000141DCF25F)
        return;
    pThis->nFirst = 0;
    for (int i = 0; i < 5; ++i)
    {
        pThis->aFirst[i].pData[0] = '\0';
        pThis->aFirst[i].nSize = 0;
    }
    for (int i = 0; i < pThis->pTabs->nTabs; ++i)
    {
        Widget* pTab = sub_0000000140163140(reinterpret_cast<Owner*>(pThis), i);
        for (int j = 0; j < pTab->nChildren; ++j)
        {
            WaypointButton* pButton = reinterpret_cast<WaypointButton*>(UI_CastWidget(GetChild(pTab, j), sub_00000001405FC760));
            if (j > 0)
                Assign(&pButton->tUp, GetChild(pTab, j - 1)->szName);
            if (j < pTab->nChildren - 1)
                Assign(&pButton->tDown, GetChild(pTab, j + 1)->szName);
        }
        if (pTab->nChildren && pTab->ppChildren[0] && pThis->nFirst < 5)
        {
            Assign(&pThis->aFirst[pThis->nFirst], pTab->ppChildren[0]->szName);
            ++pThis->nFirst;
        }
    }
}
