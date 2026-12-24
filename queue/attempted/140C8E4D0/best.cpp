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
WidgetType* sub_0000000140619B60();   // 0x0000000140619B60
WidgetType* sub_0000000140646280();   // 0x0000000140646280
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
WidgetType* sub_000000014061B110();   // 0x000000014061B110
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
// Holds a callable in place or, with bit 0 of the first word set, as a pointer to one kept elsewhere.
template <class R, class A>
struct Callable
{
    struct Body
    {
        virtual void Slot0();
        virtual R Call(A tArgument);        // +0x08
    };
    union
    {
        unsigned long long nWord;           // 0x00
        unsigned char nTag;                 // 0x00, bit 0
    };
    char aStorage[0x20];                    // 0x08

    R operator()(A tArgument)
    {
        Callable* pHolder = this;
        if (pHolder->nTag & 1)
            pHolder = reinterpret_cast<Callable*>(pHolder->nWord & ~1ull);
        return reinterpret_cast<Body*>(pHolder)->Call(tArgument);
    }
};
struct Setting
{
    char unk0x00[0xC];
    int nValue;                             // 0x0C
    char unk0x10[0x60];
    bool bDeferred;                         // 0x70
    char unk0x71[0x57];
    Callable<int, int*> tStore;             // 0xC8
    Callable<int, int*> tCheck;             // 0xF0
};
struct Object_1407B30C0;
void sub_00000001407B30C0(Object_1407B30C0* pThis);   // 0x00000001407B30C0
inline void SetValue(Setting* pSetting, int nNew)
{
    Callable<int, int*>* pStore = &pSetting->tStore;
    int nChecked = pSetting->tCheck(&nNew);
    pSetting->nValue = (*pStore)(&nChecked);
}
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs this caller reads the result as the current value; the definition is recovered as void(Pipe*)
struct OptionsPanel
{
    char unk0x000[0x1A1];
    bool bApplyNow;                         // 0x1A1
};
struct OptionRow
{
    char unk0x00[0x10];
    Setting* pSetting;                      // 0x10
    const char* szName;                     // 0x18
    char unk0x20[0x20];
    Callable<void, OptionsPanel*> tChanged; // 0x40
    Callable<void, OptionsPanel*> tApplied; // 0x68
    bool bApplyNow;                         // 0x90
};
template <class V, int N>
struct WidgetValue
{
    char unk0x00[N];
    V tValue;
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
inline bool GetWidgetValue(Widget* pWidget, int* pValue)
{
    if (Widget* pSlider = UI_CastWidget(pWidget, sub_0000000140619B60))
        *pValue = reinterpret_cast<WidgetValue<int, 0x7EC>*>(pSlider)->tValue;
    else if (Widget* pRadio = UI_CastWidget(pWidget, sub_0000000140646280))
        *pValue = reinterpret_cast<WidgetValue<int, 0x5C4>*>(pRadio)->tValue;
    else if (Widget* pDropdown = UI_CastWidget(pWidget, sub_00000001406559B0))
        *pValue = reinterpret_cast<WidgetValue<int, 0x3598>*>(pDropdown)->tValue;
    else if (Widget* pNumber = UI_CastWidget(pWidget, sub_000000014061B110))
    {
        if (!reinterpret_cast<WidgetValue<bool, 0x12E8>*>(pNumber)->tValue)
            return false;
        *pValue = reinterpret_cast<WidgetValue<int, 0x12E4>*>(pNumber)->tValue;
    }
    else if (Widget* pToggle = UI_CastWidget(pWidget, sub_000000014060BB50))
        *pValue = reinterpret_cast<WidgetValue<bool, 0xA88>*>(pToggle)->tValue;
    else
        return false;
    return true;
}

// Takes an option's value from its widget; true when it changed.
// 0x0000000140C8E4D0
bool sub_0000000140C8E4D0(OptionRow* pThis, OptionsPanel* pPanel)
{
    int bChanged = 0;
    Widget* pWidget = UI_FindDescendantByName(reinterpret_cast<Widget*>(pPanel), pThis->szName);
    if (pWidget && pThis->pSetting)
    {
        const int nOld = sub_00000001407B2D20(pThis->pSetting);
        int nNew;
        if (GetWidgetValue(pWidget, &nNew) && nOld != nNew)
        {
            SetValue(pThis->pSetting, nNew);
            if (!pThis->pSetting->bDeferred && (pPanel->bApplyNow || pThis->bApplyNow))
                sub_00000001407B30C0(reinterpret_cast<Object_1407B30C0*>(pThis->pSetting));
            pThis->tChanged(pPanel);
            pThis->tApplied(pPanel);
            reinterpret_cast<bool&>(bChanged) = true;
        }
    }
    return reinterpret_cast<bool&>(bChanged);
}
