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
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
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

struct EditBox_140D4B040
{
    char unk0x000[0x558];
    const char* szText;                     // 0x558
};
struct Dialog_140D4B350
{
    char unk0x000[0x1A0];
    EditBox_140D4B040* pName;               // 0x1A0
    Widget* pConfirm;                       // 0x1A8
};
struct Check_140D4B040
{
    virtual void Destroy(int nFlags);
    virtual bool Test(const String_140035890& tText);   // +0x08
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    Check_140D4B040* Get() { return bHeap ? reinterpret_cast<Check_140D4B040*>(nValue & ~1ull) : reinterpret_cast<Check_140D4B040*>(this); }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Validators_1403240D0
{
    Tagged14005F1C0 tFirst;                 // 0x00
    char unk0x08[0x90];

    // The link found that the constructor only ever builds the one static object, and dropped its argument.
    __forceinline Validators_1403240D0() { sub_00000001403240D0(); }
    static void sub_00000001403240D0();   // 0x00000001403240D0
    __forceinline ~Validators_1403240D0()
    {
        Check_140D4B040* pFirst;
        if (tFirst.nValue & 1)
        {
            pFirst = reinterpret_cast<Check_140D4B040*>(tFirst.nValue & ~1ull);
            if (pFirst != nullptr)
                goto destroy;
            return;
        }
        pFirst = reinterpret_cast<Check_140D4B040*>(&tFirst);
    destroy:
        pFirst->Destroy(0);
        sub_000000014005F1C0(&tFirst);
    }
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
struct FoundFolder_140D4B040
{
    char aFolder[0x18];                     // 0x00
    bool bHasValue;                         // 0x18

    ~FoundFolder_140D4B040();   // 0x0000000140095950
};
struct Store_140D4B040
{
    FoundFolder_140D4B040 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
};
extern int g_0000000141DE1624;   // 0x0000000141DE1624

inline Validators_1403240D0& GetValidators()
{
    static Validators_1403240D0 s_tValidators;
    return s_tValidators;
}
inline bool IsValidName(const char* szName)
{
    const String_140035890 tName(szName);
    return GetValidators().tFirst.Get()->Test(tName);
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

// Lets the name be confirmed only when it is allowed and not taken.
// 0x0000000140D4B040
void sub_0000000140D4B040(Dialog_140D4B350* pThis)
{
    if (IsValidName(pThis->pName->szText) && !static_cast<Store_140D4B040*>(((void*)sub_00000001407CA910()))->sub_00000001407CB6D0(g_0000000141DE1624, pThis->pName->szText).bHasValue)
        SetDisabled(pThis->pConfirm, false);
    else
        SetDisabled(pThis->pConfirm, true);
    UpdateChildren(reinterpret_cast<Widget*>(pThis));
}
