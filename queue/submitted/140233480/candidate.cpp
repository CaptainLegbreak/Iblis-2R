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

namespace Known_1400A3BB0
{
struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400A3BB0
static __declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}
struct OptionalInt_140CD1830
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same object under the type this unit uses
struct D2UnitStrc;
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
char* sub_00000001400E99F0(D2UnitStrc* pUnit);   // 0x00000001400E99F0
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
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900
struct Entry_1400E7DE0;
void sub_00000001400E7DE0(Entry_1400E7DE0* pEntry);   // 0x00000001400E7DE0
extern int g_0000000141E14920;   // 0x0000000141E14920
// iblis: differs only its first number is read here
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern int g_0000000141EDB0B8;   // 0x0000000141EDB0B8
extern int g_0000000141EDB0A4;   // 0x0000000141EDB0A4
int sub_00000001401EC160(char* szBuffer, const char* szFormat, ...);   // 0x00000001401EC160
void sub_000000014066DD50(Widget* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
// iblis: differs the same object under the type this unit uses
struct Value16_1401F2220
{
    int aValues[4];
};
extern Value16_1401F2220 g_00000001419966E8;   // 0x00000001419966E8
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Object_140CC84C0;
void sub_0000000140233DF0(Object_140CC84C0* pObject, bool bForce);   // 0x0000000140233DF0
extern bool g_0000000141E14998;   // 0x0000000141E14998
extern unsigned long long g_0000000141E14990;   // 0x0000000141E14990
void sub_0000000140197340();   // 0x0000000140197340
struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern int g_00000001419D4468;   // 0x00000001419D4468
extern int g_00000001419D416C;   // 0x00000001419D416C
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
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
    Value16_1401F2220 tTint;                // 0x6F8
    Value16_1401F2220 tDisabledTint;        // 0x708
};
struct TradePanel
{
    char unk0x000[0x168];
    Value16_1401F2220 tReadyTint;           // 0x168
    Value16_1401F2220 tWaitTint;            // 0x178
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
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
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
    pTextBox->sub_00000001406770C0();
}
inline Unit_00000001400E7DA0* FindPlayer(unsigned int nId)
{
    if (nId != 0xFFFFFFFFu)
    {
        for (Unit_00000001400E7DA0* pUnit = g_0000000141ED4900; pUnit; pUnit = pUnit->pNext)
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
    Unit_00000001400E7DA0* pPlayer = FindPlayer(g_0000000141E14920);
    if (pPlayer > nullptr)
    {
        sub_00000001400E7DE0(reinterpret_cast<Entry_1400E7DE0*>(pPlayer));
        const char* szName = pPlayer->szName;
        return { szName, *szName ? strlen(szName) : 0 };
    }
    return { g_00000001415F6C40, 0 };
}
inline void SetText(TextBoxWidget* pTextBox, const String_140035890& tText)
{
    AssignText(&pTextBox->tText, tText.pData, tText.nSize);
    pTextBox->sub_00000001406770C0();
}
inline bool IsSet(unsigned long long nKey)
{
    return Known_1400A3BB0::sub_00000001400A3BB0((const Known_1400A3BB0::Map_1400A3BB0*)g_0000000141EF6918, nKey) != 0;
}
inline TextBoxWidget* FindText(Widget* pRoot, const char* szName)
{
    return reinterpret_cast<TextBoxWidget*>(UI_CastWidget(sub_0000000140667550(pRoot, szName), sub_0000000140675C90));
}

// Keeps the trade panel up to date: both names, the gold and who has agreed.
// 0x0000000140233480
void sub_0000000140233480(TradePanel* pThis)
{
    Widget* pRoot = reinterpret_cast<Widget*>(pThis);
    if (TextBoxWidget* pText = FindText(pRoot, "name_them"))
    {
        const StringView tName = GetTraderName();
        SetText(pText, String_140035890(tName.pData, tName.nSize));
    }
    if (TextBoxWidget* pText = FindText(pRoot, "name_us"))
    {
        if (D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex))
            SetText(pText, sub_00000001400E99F0(pPlayer));
    }
    if (TextBoxWidget* pText = FindText(pRoot, "gold_amount_them"))
    {
        char szGold[100];
        sub_00000001401EC160(szGold, "%u", g_0000000141EDB0B8);
        SetText(pText, szGold);
    }
    if (TextBoxWidget* pText = FindText(pRoot, "gold_amount_us"))
    {
        char szGold[100];
        sub_00000001401EC160(szGold, "%u", g_0000000141EDB0A4);
        SetText(pText, szGold);
    }
    if (Widget* pReady = UI_CastWidget(sub_0000000140667550(pRoot, "ready_them"), sub_000000014066C0A0))
    {
        ReadyButton* pLook = reinterpret_cast<ReadyButton*>(pReady);
        if (IsSet(0x26de2837df8badc2ull))
        {
            pLook->tDisabledTint = pThis->tReadyTint;
            if (!pThis->bReadyShown)
            {
                sub_000000014066DD50(pReady, pLook->nPressedFrame, pLook->nFrame, OptionalInt_140CD1830(), OptionalInt_140CD1830());
                pThis->bReadyShown = true;
            }
        }
        else
        {
            pLook->tDisabledTint = g_00000001419966E8;
            if (pThis->bReadyShown)
            {
                sub_000000014066DD50(pReady, pLook->nPressedFrame, pLook->nFrame, OptionalInt_140CD1830(), OptionalInt_140CD1830());
                pThis->bReadyShown = false;
            }
        }
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pReady));
    }
    if (Widget* pReady = UI_CastWidget(sub_0000000140667550(pRoot, "ready_us"), sub_000000014066C0A0))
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
                pLook->tDisabledTint = g_00000001419966E8;
            SetDisabled(pReady, false);
        }
    }
    sub_0000000140233DF0(reinterpret_cast<Object_140CC84C0*>(pThis), false);
    if (g_0000000141E14998)
    {
        const Deadline tEnd = { g_0000000141E14990 + 400000000 };
        if (tEnd.HasPassed())
        {
            g_0000000141E14998 = false;
            sub_0000000140197340();
        }
        else
        {
            const unsigned int nPlayer = g_PlayerIndex;
            g_00000001419D4468 = 16;
            g_00000001419D416C = 16;
            g_0000000141EC1650 = 0;
            g_0000000141EC1648 = 0;
            g_0000000141EBE5C6 = 0;
            g_0000000141E12221[nPlayer].bActive = 0;
            g_0000000141EBE5C7 = 0;
            sub_00000001401073B0(nPlayer);
        }
    }
    UpdateChildren(pRoot);
}
