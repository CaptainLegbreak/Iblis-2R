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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
const char* StrGetStringByKey(const StringView* pName);   // 0x0000000140477D70
// iblis: differs this unit declares it on its own view of the same types
inline const char* Localize(const StringView& tKey)
{
    return StrGetStringByKey(&tKey);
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
    virtual void Update();                  // +0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void SetHidden(bool bHidden);   // +0xB8
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
    char unk0x57B[0x48D];
    String_1400357E0 tTooltip;              // 0xA08

    void SetTooltip(const String_1400357E0& tText) { tTooltip.assign(tText.pData, tText.nSize); }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct D2CharacterInfo
{
    char unk0x000[0x122];
    unsigned short wSaveFlags;              // 0x122
};
D2CharacterInfo* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs this unit declares it on its own view of the same types
void* sub_0000000140B87C30();   // 0x0000000140B87C30
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Panel_140620140
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};
Panel_140620140* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
// iblis: differs this unit declares it on its own view of the same types
extern const char g_0000000141568C30[];   // 0x0000000141568C30
template <unsigned int N>
struct FixedString : String_1400357E0
{
    char aMore[N - 0x10];                   // 0x28

    __forceinline FixedString()
    {
        nCapacity = N - 1;
        bNotOwned = 1;
    }
};
inline bool UI_IsPanelOpen(UI* pUI, const char* szName)
{
    if (!pUI)
        return false;
    Panel_140620140* pPanel = sub_0000000140620140(pUI, szName);
    return pPanel && pPanel->bOpen;
}
inline bool UI_IsPanelOpen(const char* szName)
{
    if (!g_0000000141E076A8)
        return false;
    Panel_140620140* pPanel = sub_0000000140620140(g_0000000141E076A8, szName);
    return pPanel && pPanel->bOpen;
}
struct EditBox_140CB3060
{
    char unk0x0000[0x558];
    const char* szText;                     // 0x0558
    unsigned long long nText;               // 0x0560
    unsigned long long Length() const { return nText; }
    char unk0x0568[0x12E8 - 0x568];
    bool bValid;                            // 0x12E8
};
struct ToggleWidget
{
    char unk0x000[0xA88];
    bool bOn;                               // 0xA88
};
struct Panel_140CB3060
{
    char unk0x000[0x188];
    Widget* pCreate;                        // 0x188
    char unk0x190[8];
    EditBox_140CB3060* pName;               // 0x198
    char unk0x1A0[8];
    EditBox_140CB3060* pDifficulty;                    // 0x1A8
    char unk0x1B0[0x10];
    EditBox_140CB3060* pLevel;              // 0x1C0
    EditBox_140CB3060* pPassword;           // 0x1C8
    ToggleWidget* pHide;                    // 0x1D0
};

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

inline void UpdateChildren(Widget* pThis)
{
    if (!pThis->bVisible)
        return;
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Update();
    }
}

// Lets the player create a game or not, and says why he can't.
// 0x0000000140CB3060
void sub_0000000140CB3060(Panel_140CB3060* pThis)
{
    bool bHardcore = false;
    bool bDied = false;
    if (D2CharacterInfo* pCharacter = sub_000000014047D030())
    {
        bHardcore = (pCharacter->wSaveFlags >> 2) & 1;
        bDied = (pCharacter->wSaveFlags >> 3) & 1;
    }
    UI* pUI;
    void* pTime = sub_0000000140B87C30();
    const bool bDifficulty = pThis->pDifficulty && (pThis->pDifficulty->nText == 0 || pThis->pDifficulty->nText >= 1);
    if (pThis->pName && pThis->pName->nText > 0 && bDifficulty && pThis->pPassword->bValid && pThis->pLevel->bValid && !(bHardcore && bDied)
        && (!pTime || UI_IsPanelOpen("BlockingPanel")))
    {
        SetDisabled(pThis->pCreate, false);
        pUI = g_0000000141E076A8;
    }
    else
    {
        pUI = g_0000000141E076A8;
        SetDisabled(pThis->pCreate, true);
    }
    if (bHardcore && bDied)
        pThis->pCreate->SetTooltip(String_1400357E0(Localize({ "strgamefailillegaljoinA", 23 })));
    else if (!bDifficulty)
        pThis->pCreate->SetTooltip(String_1400357E0(Localize({ "CreateGamePasswordRequirements", 30 })));
    else if (pTime && !UI_IsPanelOpen(pUI, "BlockingPanel"))
    {
        FixedString<0x80> tText;
        sub_0000000140084AD0(&tText, Localize({ "SimpleTimeRemainingFormatTooltipString", 38 }), pTime);
        pThis->pCreate->SetTooltip(tText);
    }
    else
        pThis->pCreate->SetTooltip(String_1400357E0(g_0000000141568C30, 0));
    if (pThis->pHide && pThis->pPassword)
        reinterpret_cast<Widget*>(pThis->pPassword)->SetHidden(pThis->pHide->bOn);
    UpdateChildren(reinterpret_cast<Widget*>(pThis));
}
