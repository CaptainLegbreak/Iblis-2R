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
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    bool bOpen;                             // 0x051
    char unk0x52[6];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_00000001406C36D0();   // 0x00000001406C36D0
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same object under the type this unit uses
struct UI
{
    char unk0x00[0xB8];
    bool bBusy;                             // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct KeyData
{
    char unk0x00[0x10];
    int nKey;                               // 0x10
};
struct Event_140233DF0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct D2Object140D33A80Strc;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
bool sub_0000000140D33C60(D2Object140D33A80Strc* pObject);   // 0x0000000140D33C60
void sub_0000000140D349F0(Widget* pThis);   // 0x0000000140D349F0
void sub_0000000140D347A0();   // 0x0000000140D347A0
void sub_000000014064E1A0();   // 0x000000014064E1A0
extern int g_0000000141D706AC;   // 0x0000000141D706AC
extern bool g_0000000141EF6943;   // 0x0000000141EF6943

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
inline bool IsAgeNoticeOpen()
{
    if (!g_0000000141EF6910)
        return false;
    Widget* pNotice = sub_000000014068FC60(g_0000000141EF6910, "ChineseAgeRestrictionInstructionsPanel");
    return pNotice && pNotice->bOpen;
}

// The title screen's messages: its own buttons, and any key or button that starts the game.
// 0x0000000140D33CD0
void sub_0000000140D33CD0(Widget* pThis, Event_140233DF0* pEvent)
{
    switch (pEvent->nManager)
    {
    case 0x41ac10ea7bc1c64dull:
    {
        if (!sub_0000000140D33C60(reinterpret_cast<D2Object140D33A80Strc*>(pThis)))
            return;
        const unsigned long long nMainMenu = sub_00000001400649B0("oMainMenu", 0xaf64094c86023903ull);
        const unsigned long long nEvent = pEvent->nEvent;
        if (nEvent == nMainMenu)
        {
            sub_0000000140D347A0();
        }
        else if (nEvent == sub_00000001400649B0("riggerSignIn", 0xaf64094c86023903ull))
        {
            if (Widget* pMovie = UI_CastWidget(sub_0000000140667550(pThis, "MoviePlayer"), sub_00000001406C36D0))
                pMovie->SetVisible(true);
            sub_0000000140D349F0(pThis);
        }
        else if (nEvent == sub_00000001400649B0("oExit", 0xaf64094c86023903ull))
        {
            g_0000000141D706AC = 0;
            sub_000000014064E1A0();
            g_0000000141EF6943 = true;
        }
        return;
    }
    case 0x4ae067c6248b6042ull:
    {
        const KeyData* pKey = static_cast<const KeyData*>(pEvent->pData);
        if (!sub_0000000140D33C60(reinterpret_cast<D2Object140D33A80Strc*>(pThis)))
            return;
        if (g_0000000141EF6910 && g_0000000141EF6910->bBusy)
            return;
        const bool bNotice = IsAgeNoticeOpen();
        switch (pEvent->nEvent)
        {
        case 0x1e439768f7dd4594ull:
            if (pKey->nKey >= 0xF && pKey->nKey <= 0x12)
                return;
            break;
        case 0x0c6c9a21286af9d8ull:
        case 0x02d5172cac7c938cull:
        case 0x7f26535d0beb5737ull:
        case 0xbdf8daff2e44666full:
        case 0xc3a46bd43f56ac05ull:
            break;
        default:
            return;
        }
        if (bNotice)
            return;
        sub_0000000140D349F0(pThis);
        if (g_0000000141EF6910)
            g_0000000141EF6910->bBusy = true;
        return;
    }
    }
    sub_00000001406678E0(pThis, pEvent);
}
