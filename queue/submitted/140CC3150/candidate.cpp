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
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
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
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140233DF0* pMessage);
    char unk0x08[0xB1];
    bool bGamepad;                          // 0x0B9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
inline void Send(Event_140233DF0* pMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(&g_0000000141A87F18)->Free(pMessage->pData);
}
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
        for (int nOnce = 1; nOnce; --nOnce) {}   // not original: leaves no code, settles the order of the loads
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
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0
inline void SetValue(Setting* pSetting, int nNew)
{
    Callable<int, int*>* pStore = &pSetting->tStore;
    int nChecked = pSetting->tCheck(&nNew);
    pSetting->nValue = (*pStore)(&nChecked);
}
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170F10();   // 0x0000000140170F10
struct ToggleWidget
{
    char unk0x000[0xA88];
    bool bOn;                               // 0xA88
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
inline void SetFlag(Setting_00000001400A4060* pSetting, bool bOn)
{
    SetValue(reinterpret_cast<Setting*>(pSetting), bOn);
    sub_00000001408241E0(reinterpret_cast<Object_1408241E0*>(pSetting));
}

// Leaves the colour calibration panel: keeps the choice for text to speech, accepts the options and closes the panel.
// 0x0000000140CC3150
void sub_0000000140CC3150(Widget* pThis)
{
    if (Widget* pToggle = UI_CastWidget(UI_FindDescendantByName(pThis, "TextToSpeechToggle"), sub_000000014067B4F0))
    {
        Setting* pSetting = reinterpret_cast<Setting*>(sub_0000000140170F10());
        const int nOn = reinterpret_cast<ToggleWidget*>(pToggle)->bOn;
        SetValue(pSetting, nOn);
        sub_00000001408241E0(reinterpret_cast<Object_1408241E0*>(pSetting));
    }
    const unsigned long long nEvent = sub_00000001400649B0("cceptChanges", 0xaf63fc4c860222ecull);
    const unsigned long long nManager = sub_00000001400649B0("ptionsPanelMessage", 0xaf64024c86022d1eull);
    Event_140233DF0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    Send(&tEvent);
    const unsigned long long nUnload = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    const unsigned long long nPanels = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140233DF0 tUnload;
    tUnload.pData = nullptr;
    tUnload.bFlag = true;
    tUnload.nManager = nPanels;
    tUnload.nEvent = nUnload;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tUnload), "ColorBlindCalibrationPanel", 27);
    tUnload.bFlag = true;
    Send(&tUnload);
}
