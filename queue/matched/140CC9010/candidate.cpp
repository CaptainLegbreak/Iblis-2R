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

#include <math.h>
namespace Known_1406B1C80
{
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_1406AFFA0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Splitter_1406AFFA0 : D2UIWidgetStrc
{
    char _unk0x80[0xD8 - 0x80];
    D2UIWidgetStrc* pOther;                            // +0xD8
    int nOrientation;                                  // +0xE0
};

namespace
{
// Returns how much larger the widget is than its linked widget, in height for orientation 2 and in width otherwise.
// The verified getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001406AFFA0
__declspec(noinline) int sub_00000001406AFFA0(Splitter_1406AFFA0* pWidget)
{
    if (pWidget->nOrientation == 2)
    {
        int nHeight = GetRectInlined_1406AFFA0(pWidget).tSize.nY;
        return nHeight - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nY;
    }
    return GetRectInlined_1406AFFA0(pWidget).tSize.nX - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nX;
}
}

// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_1406B1C80(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}

// Where the linked widget stands, as a share of the room it can move in.
// 0x00000001406B1C80
static __declspec(noinline) float sub_00000001406B1C80(Splitter_1406AFFA0* pWidget)
{
    int nPosition = pWidget->nOrientation == 2 ? GetPlace_1406B1C80(pWidget->pOther).tPosition.nY : GetPlace_1406B1C80(pWidget->pOther).tPosition.nX;
    return fabsf((float)nPosition / (float)sub_00000001406AFFA0(pWidget));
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
struct OptionalInt_140CD1830
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
    int ValueOr(int nOther) const { return bHasValue ? nValue : nOther; }
};
struct Widget
{
    char unk0x000[0x57A];
    bool bDisabled;                         // 0x57A
};
struct ListWidget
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void AddItem(int nItem);        // +0x98
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void Clear();                   // +0xB0
    char unk0x08[0xB8];
    struct Owner_688CF0* pScrollBar;        // 0x0C0
    char unk0xC8[0x50];
    OptionalInt_140CD1830 tSelected;        // 0x118
};
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct Profile_140CC9010
{
    char unk0x00[8];
    int nRules;                             // 0x08
};
struct Object_140CC84C0
{
    char unk0x000[0x170];
    Profile_140CC9010* pProfile;            // 0x170
    char unk0x178[0x10];
    TextBoxWidget* pHint;                   // 0x188
    ListWidget* pRules;                     // 0x190
    char unk0x198[0x20];
    Widget* pAdd;                           // 0x1B8
};
void sub_0000000140CC9220(Object_140CC84C0* pThis, bool bProfile, bool bRules);   // 0x0000000140CC9220
void sub_00000001406B1890(ListWidget* pOwner, int nIndex, int nArg3, int nArg4);   // 0x00000001406B1890
// iblis: differs the same object under the type this unit uses
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

inline void SetText(TextBoxWidget* pTextBox, const String_140035890& tText)
{
    AssignText(&pTextBox->tText, tText.pData, tText.nSize);
    pTextBox->sub_00000001406770C0();
}

inline const char* Loc(StringView tKey)
{
    return sub_00000001404C3C50(&tKey);
}
inline const char* Loc(const char* szKey, unsigned long long nKey)
{
    return Loc(StringView{ szKey, nKey });
}

inline int GetRuleCount(const Profile_140CC9010* pProfile)
{
    if (!pProfile)
        return 0;
    return pProfile->nRules;
}

// Fills the list with the chosen profile's rules, or says why it is empty.
// 0x0000000140CC9010
void sub_0000000140CC9010(Object_140CC84C0* pThis)
{
    if (!pThis->pRules || !pThis->pHint)
        return;
    const int nSelected = pThis->pRules->tSelected.ValueOr(-1);
    pThis->pRules->Clear();
    const int nRules = GetRuleCount(pThis->pProfile);
    if (pThis->pAdd)
    {
        if (static_cast<unsigned int>(nRules) >= 32)
            SetDisabled(pThis->pAdd, true);
        else
            SetDisabled(pThis->pAdd, false);
    }
    if (nRules > 0)
    {
        sub_0000000140CC9220(pThis, true, true);
        for (int i = 0; i < nRules; ++i)
            pThis->pRules->AddItem(i);
        sub_00000001406B1890(pThis->pRules, nSelected, 0, 2);
        ListWidget* pRules = pThis->pRules;
        if (Owner_688CF0* pScrollBar = pRules->pScrollBar)
        {
            const float fRatio = Known_1406B1C80::sub_00000001406B1C80((Known_1406B1C80::Splitter_1406AFFA0*)pRules);
            sub_0000000140688CF0(pScrollBar, fRatio, true);
        }
    }
    else
    {
        const Profile_140CC9010* pProfile = pThis->pProfile;
        sub_0000000140CC9220(pThis, pProfile != nullptr, false);
        SetText(pThis->pHint, String_140035890(pProfile ? Loc("ProfileNoRules", 14) : Loc("NoProfileSelected", 17)));
    }
}
