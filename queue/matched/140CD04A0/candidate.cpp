// iblis: std:c++17
#include <cstring>
#include <algorithm>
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
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
struct D2CharacterInfo
{
    char unk0x000[8];
    unsigned long long nId;                 // 0x008
    char unk0x010[0x111];
    unsigned char nLevel;                   // 0x121
    unsigned short wSaveFlags;              // 0x122
    unsigned char nGameType;                // 0x124
};
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the same object under the type this unit uses
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern int g_0000000141DBBF00;   // 0x0000000141DBBF00
extern bool g_0000000141DBBECC;   // 0x0000000141DBBECC
extern int g_0000000141DBBEC8;   // 0x0000000141DBBEC8
struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// What the lobby asks for when it looks for games.
struct GameQuery_140CD04A0
{
    unsigned long long nCharacterId;        // 0x00
    int n08;                                // 0x08
    const char* szSearch;                   // 0x10
    unsigned short wSaveFlags;              // 0x18
    unsigned char nLevel;                   // 0x1A
    unsigned int dwDifficultyMask;          // 0x1C
    int n20;                                // 0x20
    int nMode;                              // 0x24
    unsigned char nGameType;                // 0x28
};
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) void sub_0000000140B89760(const GameQuery_140CD04A0* pQuery);   // 0x0000000140B89760
struct EditBox_140CD04A0
{
    char unk0x000[0x558];
    const char* szText;                     // 0x558
};
struct Screen_140CD0970
{
    char unk0x000[0x228];
    Widget* pJoin;                          // 0x228
    char unk0x230[0x110];
    char tSelected[0x10];                   // 0x340
    char tFilter[0x148];                    // 0x350
    unsigned long long nSelected;           // 0x498

    void sub_0000000140CD04A0();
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

template <unsigned long long N>
inline void CopyText(char (&szTo)[N], const char* szFrom)
{
    const unsigned long long nFull = strlen(szFrom);
    const unsigned long long nLength = nFull < N - 1 ? nFull : N - 1;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = '\0';
}

// Asks for the games that suit the character and the text typed into the search box, and forgets the chosen one.
// 0x0000000140CD04A0
void Screen_140CD0970::sub_0000000140CD04A0()
{
    D2CharacterInfo* pCharacter = sub_000000014047D030();
    char szSearch[61];
    if (Widget* pInput = UI_CastWidget(UI_FindDescendantByName(reinterpret_cast<Widget*>(this), "SearchInput"), sub_00000001406120A0))
        CopyText(szSearch, reinterpret_cast<EditBox_140CD04A0*>(pInput)->szText);
    else
        memset(szSearch, 0, sizeof(szSearch));
    GameQuery_140CD04A0 tQuery;
    tQuery.nCharacterId = pCharacter->nId;
    tQuery.n08 = 0;
    tQuery.szSearch = szSearch[0] ? szSearch : g_0000000141568C30;
    tQuery.wSaveFlags = pCharacter->wSaveFlags;
    tQuery.nLevel = pCharacter->nLevel;
    tQuery.dwDifficultyMask = 1 << g_0000000141DBBF00;
    tQuery.n20 = 0;
    const int nMode = g_0000000141DBBECC ? g_0000000141DBBEC8 : -1;
    const unsigned char nGameType = pCharacter->nGameType;
    tQuery.nMode = nMode;
    tQuery.nGameType = nGameType;
    sub_0000000140B89760(&tQuery);
    SetDisabled(pJoin, true);
    sub_00000001404881F0(reinterpret_cast<SharedPtr_1404881F0*>(tSelected));
    reinterpret_cast<String_1400357E0*>(tFilter)->assign(g_0000000141568C30, 0);
    nSelected = 0;
}
