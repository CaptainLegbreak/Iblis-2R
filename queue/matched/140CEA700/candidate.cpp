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
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
// iblis: differs the same object under the type this unit uses
WidgetType* sub_0000000140689550();   // 0x0000000140689550
// iblis: differs the same object under the type this unit uses
extern float g_0000000141EDE590;   // 0x0000000141EDE590
struct View_14068AA30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct TabName_140D10D10
{
    View_14068AA30 tName;                   // 0x00
    char unk0x10[0x18];
};
struct Object_14068A980
{
    char unk0x000[0x558];
    TabName_140D10D10 aNames[16];           // 0x558
    char unk0x7D8[0x14];
    int nCurrent;                           // 0x7EC
};
struct ToggleButton_140CEA700
{
    char unk0x000[0xA88];
    unsigned char nMode;                    // 0xA88
};
void sub_000000014068A980(Object_14068A980* pThis);   // 0x000000014068A980
void sub_000000014068A890(Object_14068A980* pTabs, const View_14068AA30& tName);   // 0x000000014068A890
// iblis: differs the same object under the type this unit uses
void sub_000000014067BB50(Widget* pObject, unsigned char nMode);   // 0x000000014067BB50
// iblis: differs the same object under the type this unit uses
struct Handler_140CEA700
{
    virtual void Slot0();
    virtual void Apply(Widget* pPanel);     // +0x08
};
Handler_140CEA700* sub_0000000140D10430(Widget* pPanel, const View_14068AA30& tName);   // 0x0000000140D10430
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
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

inline bool UI_IsGamepad()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bGamepad;
    return g_0000000141EDE590 > 0.0f;
}
// A length as an int, read back through a reference: this keeps the compiler from folding a literal's length early.
__forceinline int ToInt(unsigned long long nSize)
{
    int nLength = static_cast<int>(nSize);
    int& nResult = nLength;
    return nResult;
}
inline int Compare(const View_14068AA30& tFirst, const View_14068AA30& tSecond)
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
// 0x0000000140CEA700
void sub_0000000140CEA700(Widget* pThis)
{
    if (UI_IsGamepad())
    {
        Widget* pParty = UI_CastWidget(UI_FindDescendantByName(pThis, "ShowParty"), sub_000000014067B4F0);
        Widget* pNames = UI_CastWidget(UI_FindDescendantByName(pThis, "ShowNames"), sub_000000014067B4F0);
        if (pParty && pNames)
        {
            if (!reinterpret_cast<ToggleButton_140CEA700*>(pParty)->nMode)
            {
                sub_000000014067BB50(pNames, 0);
                SetDisabled(pNames, true);
                sub_0000000140D10430(pThis, { "ShowNames", 9 })->Apply(pThis);
            }
            else
                SetDisabled(pNames, false);
        }
    }
    else
    {
        Object_14068A980* pParty = reinterpret_cast<Object_14068A980*>(UI_CastWidget(UI_FindDescendantByName(pThis, "ShowParty"), sub_0000000140689550));
        Object_14068A980* pNames = reinterpret_cast<Object_14068A980*>(UI_CastWidget(UI_FindDescendantByName(pThis, "ShowNames"), sub_0000000140689550));
        if (pParty && pNames)
        {
            if (Compare(pParty->aNames[pParty->nCurrent].tName, { "No", 2 }) == 0)
            {
                sub_000000014068A890(pNames, { "No", 2 });
                sub_0000000140D10430(pThis, { "ShowNames", 9 })->Apply(pThis);
            }
            else
                sub_000000014068A980(pNames);
        }
    }
}
