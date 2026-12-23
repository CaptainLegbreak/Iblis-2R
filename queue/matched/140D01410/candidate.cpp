// iblis: std:c++17
// The link knew which registers these two leave alone.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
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

struct OptionalInt_140CD1830
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
    int ValueOr(int nOther) const { return bHasValue ? nValue : nOther; }
};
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
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same object under the type this unit uses
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
void sub_000000014066DD50(Widget* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
// iblis: differs the same object under the type this unit uses
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
struct D2QuestRecordStrc
{
    unsigned char* pBits;                   // 0x00
};
D2QuestRecordStrc* sub_0000000140180070();   // 0x0000000140180070
// iblis: differs the same object under the type this unit uses
extern const int g_dwBitMasks[];   // 0x000000014165ABB0
void sub_0000000140147FE0(unsigned char nCommand, unsigned short nId);   // 0x0000000140147FE0
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
struct AnimatedImage_140D01410
{
    char unk0x00[0x90];
    int nFrame;                             // 0x90
};
struct QuestButton_140D01410
{
    char unk0x000[0x579];
    bool bHovered;                          // 0x579
    bool bDisabled;                         // 0x57A
    char unk0x57B[0x16D];
    int nFrame;                             // 0x6E8
    char unk0x6EC[0x3A4];
    unsigned int dwFrameTime;               // 0xA90
    int nFirstFrame;                        // 0xA94
    int nLastFrame;                         // 0xA98
    int nA9C;                               // 0xA9C
    int nAA0;                               // 0xAA0
    int nAA4;                               // 0xAA4
    int nAA8;                               // 0xAA8
    int nState;                             // 0xAAC
    char unk0xAB0[8];
    unsigned int dwLastFrame;               // 0xAB8
    char unk0xABC[4];
    Widget* pHighlight;                     // 0xAC0
};
struct Panel_140D01330;
void sub_0000000140D01330(Panel_140D01330* pThis);   // 0x0000000140D01330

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

inline void SetFrames(QuestButton_140D01410* pThis, int nFirst, int nSecond)
{
    sub_000000014066DD50(reinterpret_cast<Widget*>(pThis), nFirst, nSecond, OptionalInt_140CD1830(), OptionalInt_140CD1830());
}
inline void ShowImage(Widget* pImage, bool bShow)
{
    if (pImage)
    {
        pImage->SetVisible(bShow);
        pImage->SetEnabled(bShow);
    }
}
inline void SetImageFrame(Widget* pImage, int nFrame)
{
    if (pImage)
        reinterpret_cast<AnimatedImage_140D01410*>(pImage)->nFrame = nFrame;
}
inline void QUESTRECORD_SetQuestState(D2QuestRecordStrc* pRecord, int nQuest, int nState)
{
    D2_ASSERT(pRecord);
    unsigned char* pBits = pRecord->pBits;
    const long long nBit = static_cast<long long>(nQuest * 16) + nState;
    pBits[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

// Puts the quest's button into a state: just completed (which plays the seal once), open, not begun or done.
// 0x0000000140D01410
void sub_0000000140D01410(QuestButton_140D01410* pThis, int nState, int nQuest)
{
    const int nOldState = pThis->nState;
    pThis->nState = nState;
    pThis->pHighlight->SetEnabled(false);
    if (nState != nOldState)
        SetDisabled(reinterpret_cast<Widget*>(pThis), false);
    Widget* pSeal = UI_CastWidget(sub_0000000140667550(reinterpret_cast<Widget*>(pThis), "QuestComplete"), sub_000000014066BE80);
    switch (nState)
    {
    case 0:
    {
        const unsigned int dwTime = GetTickCount();
        int nFrame = pThis->nFrame;
        if (nOldState != 0)
        {
            nFrame = pThis->nFirstFrame;
            pThis->dwLastFrame = dwTime;
            if (pSeal)
            {
                pSeal->SetVisible(true);
                pSeal->SetEnabled(true);
                SetImageFrame(pSeal, nFrame);
            }
        }
        else if (dwTime - pThis->dwLastFrame > pThis->dwFrameTime)
        {
            pThis->dwLastFrame = dwTime;
            if (nFrame == 1)
                sub_000000014010F530(14, nullptr, nullptr, nullptr, false);
            SetImageFrame(pSeal, nFrame);
            ++nFrame;
            if (nFrame > pThis->nLastFrame)
            {
                nFrame = pThis->nLastFrame;
                ShowImage(pSeal, false);
                QUESTRECORD_SetQuestState(sub_0000000140180070(), nQuest, 12);
                sub_0000000140147FE0(0x4C, static_cast<unsigned short>(nQuest));
            }
        }
        SetFrames(pThis, nFrame, nFrame);
        break;
    }
    case 1:
        if (pThis->bHovered)
            pThis->pHighlight->SetEnabled(true);
        SetFrames(pThis, pThis->nAA4, pThis->nAA4);
        ShowImage(pSeal, false);
        break;
    case 2:
        SetDisabled(reinterpret_cast<Widget*>(pThis), true);
        SetFrames(pThis, pThis->nAA8, pThis->nAA8);
        break;
    case 3:
        SetFrames(pThis, pThis->nA9C, pThis->nAA0);
        break;
    }
    sub_0000000140D01330(reinterpret_cast<Panel_140D01330*>(pThis));
}
