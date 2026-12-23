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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// non-original name: assigns the text to the string at pString.
__forceinline void AssignText(void* pString, const char* pText, unsigned long long nLength)
{
    static_cast<String_140035890*>(pString)->assign(pText, nLength);
}
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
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
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct UI
{
    char unk0x00[0xB9];
    bool bGamepad;                          // 0x0B9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Panel_14068FC60
{
    char unk0x00[0x51];
    bool bOpen;                             // 0x51
};
Panel_14068FC60* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
// iblis: differs the same object under the type this unit uses
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_0000000141EC1690;   // 0x0000000141EC1690
extern int g_00000001419F525C;   // 0x00000001419F525C
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned long long g_00000001419EB7F8;   // 0x00000001419EB7F8
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
struct Panel_0000000140CDDEA0;
int sub_0000000140CDDF20(Panel_0000000140CDDEA0* pPanel);   // 0x0000000140CDDF20
void sub_000000014066D170(void* pObject);   // 0x000000014066D170
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
    D2UIPointStrc operator-() const { return D2UIPointStrc(-nX, -nY); }
};
inline D2UIPointStrc operator+(const D2UIPointStrc& a, const D2UIPointStrc& b) { return D2UIPointStrc(a.nX + b.nX, a.nY + b.nY); }
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct Portrait
{
    char unk0x000[0x50];
    bool bActive;                           // 0x050
    char unk0x051[0xF3];
    bool bRunning;                          // 0x144
};
struct Panel_140CDE800
{
    char unk0x000[0x52];
    bool bFitToParent;                      // 0x052
    char unk0x053[0x1D];
    D2UIRectStrc tRect;                     // 0x070
    char unk0x080[0x4F9];
    bool bHovered;                          // 0x579
    bool bDisabled;                         // 0x57A
    char unk0x57B[0x51D];
    bool bActive;                           // 0xA98
    char unk0xA99[3];
    D2UIPointStrc tHireOffset;              // 0xA9C
    D2UIPointStrc tHireExtra;               // 0xAA4
    D2UIPointStrc tMapOffset;               // 0xAAC
    D2UIPointStrc tMapExtra;                // 0xAB4
    char unk0xABC[0x34];
    String_140035890 aNames[8];             // 0xAF0
    char unk0xC30[8];
    D2UIPointStrc tChatOffset;              // 0xC38
    char unk0xC40[0x10];
    Widget* pText;                          // 0xC50
    bool bHireMoved;                        // 0xC58
    bool bMapMoved;                         // 0xC59
    bool bChatMoved;                        // 0xC5A
    unsigned int nState;                    // 0xC5C
    Portrait* pPortrait;                    // 0xC60
    unsigned long long nStarted;            // 0xC68

    D2UIRectStrc GetPlace() const
    {
        if (bFitToParent)
            return D2UIRectStrc(0, 0, 0, 0);
        return tRect;
    }
    void SetPosition(int nX, int nY)
    {
        tRect.tPosition.nX = nX;
        tRect.tPosition.nY = nY;
    }
    void MoveBy(const D2UIPointStrc& tOffset)
    {
        const D2UIRectStrc tPlace = GetPlace();
        SetPosition(tPlace.tPosition.nX + tOffset.nX, tPlace.tPosition.nY + tOffset.nY);
    }
};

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
inline Panel_14068FC60* UI_GetPanel(const char* szName)
{
    return g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, szName) : nullptr;
}
inline void ShowText(Widget* pText, bool bShow)
{
    pText->SetVisible(bShow);
    pText->SetEnabled(bShow);
}

inline D2UIPointStrc Copy(const D2UIPointStrc& tPoint)
{
    return tPoint;
}
inline D2UIPointStrc Copy2(const D2UIPointStrc& tPoint)
{
    D2UIPointStrc tResult = tPoint;
    const D2UIPointStrc& tRef = tResult;
    return tRef;
}
inline D2UIPointStrc Copy3(D2UIPointStrc tPoint)
{
    return tPoint;
}
struct Held { D2UIPointStrc t; };
inline D2UIPointStrc Copy4(const D2UIPointStrc& tPoint)
{
    Held tHeld;
    tHeld.t = tPoint;
    const Held& tRef = tHeld;
    return tRef.t;
}
inline D2UIPointStrc Back(const D2UIPointStrc& tPoint)
{
    const D2UIPointStrc tBack(-tPoint.nX, -tPoint.nY);
    return tBack;
}
inline D2UIPointStrc Back2(const D2UIPointStrc& tPoint)
{
    D2UIPointStrc tBack;
    tBack.nX = -tPoint.nX;
    tBack.nY = -tPoint.nY;
    const D2UIPointStrc& tRef = tBack;
    return tRef;
}
inline D2UIPointStrc Back3(const D2UIPointStrc& tPoint)
{
    Held tHeld;
    tHeld.t.nX = -tPoint.nX;
    tHeld.t.nY = -tPoint.nY;
    return tHeld.t;
}

// Keeps the skill panel clear of the other panels, and shows the name and the timer of what it stands for.
// 0x0000000140CDE800
void sub_0000000140CDE800(Panel_140CDE800* pThis, long long nUnused2, long long nUnused3, long long nUnused4)
{
    const int nMode = g_0000000141EC1690;
    Panel_14068FC60* pHire = UI_GetPanel("HireMenuPanel");
    const bool bHire = UI_IsGamepad() && pHire && pHire->bOpen;
    const bool bMoveHire = (nMode == 2 || bHire) && pThis->bActive;
    const int nBig = g_00000001419F525C;
    if (pThis->bHireMoved != bMoveHire)
    {
        D2UIPointStrc tOffset = pThis->tHireOffset;
        if (nBig)
            tOffset = tOffset + pThis->tHireExtra;
        pThis->MoveBy(!bMoveHire ? Copy(-tOffset) : tOffset);
        pThis->bHireMoved = bMoveHire;
    }
    // non-original: the flag lives in an unused argument's home, which only changes two scratch registers below
    bool& bMoveMap = *reinterpret_cast<bool*>(&nUnused4);
    bMoveMap = nMode == 1 && pThis->bActive;
    if (pThis->bMapMoved != bMoveMap)
    {
        D2UIPointStrc tOffset = pThis->tMapOffset;
        if (nBig)
            tOffset = tOffset + pThis->tMapExtra;
        pThis->MoveBy(!bMoveMap ? Copy(-tOffset) : tOffset);
        pThis->bMapMoved = bMoveMap;
    }
    const bool bMoveChat = sub_00000001400A03E0(6) && pThis->bActive;
    if (pThis->bChatMoved != bMoveChat)
    {
        pThis->MoveBy(bMoveChat ? pThis->tChatOffset : Copy(-pThis->tChatOffset));
        pThis->bChatMoved = bMoveChat;
    }
    pThis->nState = sub_0000000140CDDF20(reinterpret_cast<Panel_0000000140CDDEA0*>(pThis));
    if (pThis->nState)
    {
        if (!g_0000000141EBE4B7)
            pThis->bDisabled = false;
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(reinterpret_cast<Widget*>(pThis)));
    }
    else
    {
        SetDisabled(reinterpret_cast<Widget*>(pThis), true);
        if (pThis->pPortrait && pThis->pPortrait->bActive)
            pThis->pPortrait->bRunning = false;
        pThis->bHovered = false;
    }
    if (static_cast<unsigned int>(pThis->nState) < 8)
    {
        if (pThis->bActive && pThis->pText)
        {
            if (pThis->bDisabled)
            {
                pThis->pText->SetVisible(false);
                pThis->pText->SetEnabled(false);
            }
            else
            {
            TextBoxWidget* pText = reinterpret_cast<TextBoxWidget*>(pThis->pText);
            const String_140035890& tName = pThis->aNames[pThis->nState];
            AssignText(&pText->tText, tName.pData, tName.nSize);
            pText->sub_00000001406770C0();
            pThis->pText->SetVisible(true);
            pThis->pText->SetEnabled(true);
            }
        }
        else if (pThis->pText)
        {
            pThis->pText->SetVisible(false);
            pThis->pText->SetEnabled(false);
        }
    }
    else
        pThis->nState = 0;
    if (pThis->pPortrait && pThis->pPortrait->bActive)
    {
        if (g_0000000141EBE4B7)
        {
            if (g_00000001419EB7F8 <= 0)
                pThis->pPortrait->bRunning = false;
        }
        else if ((TIME_GetNanoseconds() - pThis->nStarted) / 1000000000.0f >= 60.0f)
            pThis->pPortrait->bRunning = false;
    }
    sub_000000014066D170(pThis);
}
