// iblis: std:c++17
// The link knew which registers these two leave alone.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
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
    virtual void Refresh();                 // +0x18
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
struct StatList
{
    char unk0x00[0x1C];
    int flags;                              // 0x1C (negative: an extended list)
    char unk0x20[0xB10];
    unsigned int StatFlags[1];              // 0xB30 one bit per states.txt row
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x84];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// STATES_CheckState, inlined by LTCG.
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    const int nType = pUnit ? pUnit->dwUnitType : 6;
    switch (nType)
    {
    case 0:
    case 1:
    case 3:
    {
        const unsigned char nVersion = pUnit->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (nState < g_aDataTables[nVersion].pDataTables->nFlagCount)
        {
            StatList* pStatList = pUnit->stats;
            if (pStatList && pStatList->flags < 0)
                return pStatList->StatFlags[nState >> 5] & (1 << (nState & 31));
        }
        break;
    }
    }
    return 0;
}
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
void sub_000000014060C1B0(Widget* pObject, unsigned char nMode);   // 0x000000014060C1B0
// iblis: differs the same object under the type this unit uses
struct Unlocks_14029CF50;
float sub_000000014029CF50(const Unlocks_14029CF50* pUnlocks, unsigned char nKind);   // 0x000000014029CF50
struct FillPanel_1406056C0
{
    void SetFill(float fNewFill);   // 0x00000001406056C0
};
struct Entry_140C4BB50
{
    char unk0x000[0x558];
    unsigned char nReward;                  // 0x558
    char unk0x559[7];
    Unlocks_14029CF50* pChronicle;          // 0x560
    Widget* pBar;                           // 0x568
    TextBoxWidget* pPercent;                // 0x570
    char unk0x578[0x10];
    Widget* pReward;                        // 0x588
};

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
__forceinline bool HasState(int nState)
{
    return STATES_CheckState(sub_000000014006B290(g_PlayerIndex), nState) != 0;
}

// Shows how far a chronicle reward is, and whether the player has it switched on.
// 0x0000000140C4BB50
void sub_0000000140C4BB50(Entry_140C4BB50* pThis)
{
    if (!pThis->pChronicle || pThis->nReward == 3)
        return;
    const float fProgress = sub_000000014029CF50(pThis->pChronicle, pThis->nReward);
    if (pThis->pBar)
    {
        reinterpret_cast<FillPanel_1406056C0*>(pThis->pBar)->SetFill(fProgress);
        pThis->pBar->Refresh();
    }
    if (pThis->pPercent)
    {
        String_1400357E0 tText;
        sub_0000000140084AD0(&tText, Localize({ "ChronicleEntryCompletePercent", 29 }), static_cast<int>(fProgress * 100.0f));
        SetText(pThis->pPercent, tText.pData);
    }
    if (pThis->pReward)
    {
        if (static_cast<int>(fProgress))
            SetDisabled(pThis->pReward, false);
        else
            SetDisabled(pThis->pReward, true);
        switch (pThis->nReward)
        {
        case 0:
        {
            Widget* pReward = pThis->pReward;
            sub_000000014060C1B0(pReward, HasState(0xDB));
            break;
        }
        case 1:
        {
            Widget* pReward = pThis->pReward;
            sub_000000014060C1B0(pReward, HasState(0xDA));
            break;
        }
        case 2:
        {
            Widget* pReward = pThis->pReward;
            sub_000000014060C1B0(pReward, HasState(0xDC));
            break;
        }
        }
    }
}
