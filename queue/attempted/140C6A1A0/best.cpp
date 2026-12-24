// iblis: std:c++17
// The link knew which registers these two leave alone.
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
struct PanelGroup
{
    char unk0x000[0x190];
    Widget* pFocused;                       // 0x190
};
struct UI
{
    char unk0x00[0xB9];
    bool bGamepad;                          // 0x0B9
    char unk0xBA[0x16];
    PanelGroup* pGroup;                     // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
// iblis: differs the same object under the type this unit uses
WidgetType* sub_0000000140619B60();   // 0x0000000140619B60
// iblis: differs the same object under the type this unit uses
extern float g_0000000141DEF328;   // 0x0000000141DEF328
struct View_14061B040
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct TabName_140C8E300
{
    View_14061B040 tName;                   // 0x00
    char unk0x10[0x18];
};
struct Object_14061AF90
{
    char unk0x000[0x558];
    TabName_140C8E300 aNames[16];           // 0x558
    char unk0x7D8[0x14];
    int nCurrent;                           // 0x7EC
};
struct ToggleButton_140C6A1A0
{
    char unk0x000[0xA88];
    unsigned char nMode;                    // 0xA88
};
void sub_000000014061AF90(Object_14061AF90* pThis);   // 0x000000014061AF90
void sub_000000014061AEA0(Object_14061AF90* pTabs, const View_14061B040& tName);   // 0x000000014061AEA0
// iblis: differs the same object under the type this unit uses
void sub_000000014060C1B0(Widget* pObject, unsigned char nMode);   // 0x000000014060C1B0
// iblis: differs the same object under the type this unit uses
struct Handler_140C6A1A0
{
    virtual void Slot0();
    virtual void Apply(Widget* pPanel);     // +0x08
};
Handler_140C6A1A0* sub_0000000140C8DA70(Widget* pPanel, const View_14061B040& tName);   // 0x0000000140C8DA70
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

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

inline bool UI_IsGamepad()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bGamepad;
    return g_0000000141DEF328 > 0.0f;
}
// A length as an int, read back through a reference: this keeps the compiler from folding a literal's length early.
__forceinline int ToInt(unsigned long long nSize)
{
    int nLength = static_cast<int>(nSize);
    int& nResult = nLength;
    return nResult;
}
inline int Compare(const View_14061B040& tFirst, const View_14061B040& tSecond)
{
    unsigned long long nCount = tFirst.nSize;
    if (nCount > tSecond.nSize)
        nCount = ToInt(tSecond.nSize);
    if (nCount)
    {
        const int nResult = memcmp(tFirst.pData, tSecond.pData, nCount);
        if (nResult != 0)
            return nResult;
    }
    return static_cast<int>(tFirst.nSize) - static_cast<int>(tSecond.nSize);
}

// Without the party shown its names can't be either: turns the option off, or gives it back.
// 0x0000000140C6A1A0
void sub_0000000140C6A1A0(Widget* pThis)
{
    if (UI_IsGamepad())
    {
        Widget* pParty = UI_CastWidget(UI_FindDescendantByName(pThis, "ShowParty"), sub_000000014060BB50);
        Widget* pNames = UI_CastWidget(UI_FindDescendantByName(pThis, "ShowNames"), sub_000000014060BB50);
        if (pParty && pNames)
        {
            if (!reinterpret_cast<ToggleButton_140C6A1A0*>(pParty)->nMode)
            {
                sub_000000014060C1B0(pNames, 0);
                SetDisabled(pNames, true);
                sub_0000000140C8DA70(pThis, { "ShowNames", 9 })->Apply(pThis);
            }
            else
                SetDisabled(pNames, false);
        }
    }
    else
    {
        Object_14061AF90* pParty = reinterpret_cast<Object_14061AF90*>(UI_CastWidget(UI_FindDescendantByName(pThis, "ShowParty"), sub_0000000140619B60));
        Object_14061AF90* pNames = reinterpret_cast<Object_14061AF90*>(UI_CastWidget(UI_FindDescendantByName(pThis, "ShowNames"), sub_0000000140619B60));
        if (pParty && pNames)
        {
            if (Compare(pParty->aNames[pParty->nCurrent].tName, { "No", 2 }) == 0)
            {
                sub_000000014061AEA0(pNames, { "No", 2 });
                sub_0000000140C8DA70(pThis, { "ShowNames", 9 })->Apply(pThis);
            }
            else
                sub_000000014061AF90(pNames);
        }
    }
}
