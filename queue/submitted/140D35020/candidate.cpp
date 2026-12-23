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
WidgetType* sub_00000001406C36D0();   // 0x00000001406C36D0
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same object under the type this unit uses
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
struct MovieMessage
{
    char szPath[0x104];                     // 0x000
    char szSubtitles[0x104];                // 0x104

    MovieMessage() : szPath{}, szSubtitles{} {}
};
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);
#pragma intrinsic(memcpy)
struct MoviePlayer
{
    char unk0x00[0x90];
    bool bPlaying;                          // 0x90
};
struct TitlePanel
{
    char unk0x000[0x168];
    bool bStarted;                          // 0x168
};
bool sub_00000001407CCEB0(const char* szName, unsigned int nValue);   // 0x00000001407CCEB0
void sub_0000000140D34990();   // 0x0000000140D34990
extern void* g_000000014171B3A8[];   // 0x000000014171B3A8
struct Bound
{
    char unk0x00[8];
    TitlePanel* pPanel;                     // 0x08
};
struct Bind
{
    void (*pfn)();                          // 0x00
    Bound tBound;                           // 0x08

    Bind(void (*pfnNew)(), TitlePanel* pPanel) : pfn(pfnNew) { tBound.pPanel = pPanel; }
};
struct Callback
{
    void** pVtbl;                           // 0x00
    void (*pfn)();                          // 0x08
    Bound tBound;                           // 0x10
    void* aWords[2];

    Callback(const Bind& t) : pfn(t.pfn), tBound(t.tBound)
    {
        pVtbl = g_000000014171B3A8;
    }
};
void sub_000000014008C510(Callback* pCallback);   // 0x000000014008C510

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

// Opens the title screen: starts the logo's film when none is playing and asks to be told about the player's sign-in.
// 0x0000000140D35020
void sub_0000000140D35020(TitlePanel* pThis)
{
    {
        const unsigned long long nEvent = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        const unsigned long long nManager = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Event_140233DF0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nManager;
        tEvent.nEvent = nEvent;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "TitleScreenPanel", 17);
        tEvent.bFlag = true;
        Send(&tEvent);
    }
    Widget* pMovie = UI_CastWidget(sub_0000000140667550(reinterpret_cast<Widget*>(pThis), "MoviePlayer"), sub_00000001406C36D0);
    if (pMovie && !reinterpret_cast<MoviePlayer*>(pMovie)->bPlaying)
    {
        MovieMessage tMovie;
        memcpy(tMovie.szPath, "data/hd/global/video/logoloop.webm", 34);
        tMovie.szPath[34] = 0;
        const unsigned long long nEvent = sub_00000001400649B0("layLooped", 0xaf640d4c86023fcfull);
        const unsigned long long nManager = sub_00000001400649B0("oviePlayerMessage", 0xaf64004c860229b8ull);
        Event_140233DF0 tEvent;
        tEvent.pData = nullptr;
        tEvent.nManager = nManager;
        tEvent.nEvent = nEvent;
        tEvent.bFlag = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &tMovie, sizeof(tMovie));
        Send(&tEvent);
    }
    sub_00000001407CCEB0("First Time", 1);
    pThis->bStarted = true;
    Callback tCallback(Bind(sub_0000000140D34990, pThis));
    sub_000000014008C510(&tCallback);
}
