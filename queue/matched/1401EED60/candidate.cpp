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

namespace Known_1400932B0
{
struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}
struct OptionalInt_140C567B0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
    int ValueOr(int nOther) const { return bHasValue ? nValue : nOther; }
};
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
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// non-original name: assigns the text to the string at pString.
__forceinline void AssignText(void* pString, const char* pText, unsigned long long nLength)
{
    static_cast<String_1400357E0*>(pString)->assign(pText, nLength);
}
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
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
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
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
struct D2UnitStrc;
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
char* sub_00000001400D2000(D2UnitStrc* pUnit);   // 0x00000001400D2000
struct Node_00000001400E7DA0
{
    int nId;                                // 0x00
    Node_00000001400E7DA0* pNext;           // 0x08
};
struct Unit_00000001400E7DA0
{
    char unk0x000[0x48];
    int nId;                                // 0x048
    char unk0x04C[0x2C];
    Node_00000001400E7DA0* pNodes;          // 0x078
    char unk0x080[0x7F];
    char szName[0x49];                      // 0x0FF
    Unit_00000001400E7DA0* pNext;           // 0x148
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
struct Entry_1400D0690;
void sub_00000001400D0690(Entry_1400D0690* pEntry);   // 0x00000001400D0690
extern int g_0000000141D256A0;   // 0x0000000141D256A0
// iblis: differs only its first number is read here
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern int g_0000000141DEBE50;   // 0x0000000141DEBE50
extern int g_0000000141DEBE3C;   // 0x0000000141DEBE3C
int sub_00000001401A9B90(char* szBuffer, const char* szFormat, ...);   // 0x00000001401A9B90
void sub_00000001405FE410(Widget* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410
// iblis: differs the same object under the type this unit uses
struct Value16_1401AFB00
{
    int aValues[4];
};
extern Value16_1401AFB00 g_00000001418A7488;   // 0x00000001418A7488
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Object_140C4D2B0;
void sub_00000001401EF7C0(Object_140C4D2B0* pObject, bool bForce);   // 0x00000001401EF7C0
extern bool g_0000000141D25718;   // 0x0000000141D25718
extern unsigned long long g_0000000141D25710;   // 0x0000000141D25710
void sub_000000014015EE90();   // 0x000000014015EE90
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct Deadline
{
    unsigned long long nTime;
    bool HasPassed() const { return TIME_GetNanoseconds() >= nTime; }
};
struct ReadyButton
{
    char unk0x000[0x6E8];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    char unk0x6F0[8];
    Value16_1401AFB00 tTint;                // 0x6F8
    Value16_1401AFB00 tDisabledTint;        // 0x708
};
struct TradePanel
{
    char unk0x000[0x168];
    Value16_1401AFB00 tReadyTint;           // 0x168
    Value16_1401AFB00 tWaitTint;            // 0x178
    bool bReadyShown;                       // 0x188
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

inline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
inline Unit_00000001400E7DA0* FindPlayer(unsigned int nId)
{
    if (nId != 0xFFFFFFFFu)
    {
        for (Unit_00000001400E7DA0* pUnit = g_0000000141DE5628; pUnit; pUnit = pUnit->pNext)
        {
            if (pUnit->nId == nId)
                return pUnit;
            for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
            {
                if (pNode->nId == nId)
                    return pUnit;
            }
        }
    }
    return nullptr;
}
inline StringView GetTraderName()
{
    Unit_00000001400E7DA0* pPlayer = FindPlayer(g_0000000141D256A0);
    if (pPlayer > nullptr)
    {
        sub_00000001400D0690(reinterpret_cast<Entry_1400D0690*>(pPlayer));
        const char* szName = pPlayer->szName;
        return { szName, *szName ? strlen(szName) : 0 };
    }
    return { g_0000000141568C30, 0 };
}
inline void SetText(TextBoxWidget* pTextBox, const String_1400357E0& tText)
{
    AssignText(&pTextBox->tText, tText.pData, tText.nSize);
    pTextBox->sub_0000000140607800();
}
inline bool IsSet(unsigned long long nKey)
{
    return Known_1400932B0::sub_00000001400932B0((const Known_1400932B0::Map_1400932B0*)g_0000000141E076B0, nKey) != 0;
}
inline TextBoxWidget* FindText(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<TextBoxWidget*>(UI_CastWidget(sub_00000001405F7C10(pRoot, szName), sub_00000001406063D0));
}

// Keeps the trade panel up to date: both names, the gold and who has agreed.
// 0x00000001401EED60
void sub_00000001401EED60(TradePanel* pThis)
{
    Widget* pRoot = reinterpret_cast<Widget*>(pThis);
    if (TextBoxWidget* pText = FindText(pRoot, "name_them"))
    {
        const StringView tName = GetTraderName();
        SetText(pText, String_1400357E0(tName.pData, tName.nSize));
    }
    if (TextBoxWidget* pText = FindText(pRoot, "name_us"))
    {
        if (D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex))
            SetText(pText, sub_00000001400D2000(pPlayer));
    }
    if (TextBoxWidget* pText = FindText(pRoot, "gold_amount_them"))
    {
        char szGold[100];
        sub_00000001401A9B90(szGold, "%u", g_0000000141DEBE50);
        SetText(pText, szGold);
    }
    if (TextBoxWidget* pText = FindText(pRoot, "gold_amount_us"))
    {
        char szGold[100];
        sub_00000001401A9B90(szGold, "%u", g_0000000141DEBE3C);
        SetText(pText, szGold);
    }
    if (Widget* pReady = UI_CastWidget(sub_00000001405F7C10(pRoot, "ready_them"), sub_00000001405FC760))
    {
        ReadyButton* pLook = reinterpret_cast<ReadyButton*>(pReady);
        if (IsSet(0x26de2837df8badc2ull))
        {
            pLook->tDisabledTint = pThis->tReadyTint;
            if (!pThis->bReadyShown)
            {
                sub_00000001405FE410(pReady, pLook->nPressedFrame, pLook->nFrame, OptionalInt_140C567B0(), OptionalInt_140C567B0());
                pThis->bReadyShown = true;
            }
        }
        else
        {
            pLook->tDisabledTint = g_00000001418A7488;
            if (pThis->bReadyShown)
            {
                sub_00000001405FE410(pReady, pLook->nPressedFrame, pLook->nFrame, OptionalInt_140C567B0(), OptionalInt_140C567B0());
                pThis->bReadyShown = false;
            }
        }
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pReady));
    }
    if (Widget* pReady = UI_CastWidget(sub_00000001405F7C10(pRoot, "ready_us"), sub_00000001405FC760))
    {
        ReadyButton* pLook = reinterpret_cast<ReadyButton*>(pReady);
        if (IsSet(0x92290ab1a63553b9ull))
        {
            pLook->tTint = pThis->tWaitTint;
            SetDisabled(pReady, true);
        }
        else
        {
            if (IsSet(0x09b5174d9de80534ull) || IsSet(0x69d7b777a08f2e84ull))
                pLook->tDisabledTint = pThis->tReadyTint;
            else
                pLook->tDisabledTint = g_00000001418A7488;
            SetDisabled(pReady, false);
        }
    }
    sub_00000001401EF7C0(reinterpret_cast<Object_140C4D2B0*>(pThis), false);
    if (g_0000000141D25718)
    {
        const Deadline tEnd = { g_0000000141D25710 + 400000000 };
        if (tEnd.HasPassed())
        {
            g_0000000141D25718 = false;
            sub_000000014015EE90();
        }
        else
        {
            const unsigned int nPlayer = g_PlayerIndex;
            g_00000001418E5488 = 16;
            g_00000001418E518C = 16;
            g_0000000141DD2378 = 0;
            g_0000000141DD2370 = 0;
            g_0000000141DCF2EE = 0;
            g_0000000141D22FE1[nPlayer].bActive = 0;
            g_0000000141DCF2EF = 0;
            sub_00000001400E98D0(nPlayer);
        }
    }
    UpdateChildren(pRoot);
}
