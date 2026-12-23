// iblis: std:c++17
// The link knew which registers these two leave alone.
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

struct LootFilterString
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct LootFilterCheckResult
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    long long nCapacity;                               // +0x10, negative: the buffer is not on the heap
    char _unk0x18[0x10];
    bool bError;                                       // +0x28
};

struct LootFilterAllocator;
struct LootFilterAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(LootFilterAllocator* pAllocator, void* pBlock);   // +0x20
};
struct LootFilterAllocator
{
    const LootFilterAllocatorVTable* pVTable;
};

LootFilterCheckResult* sub_0000000140325F80_CheckName(LootFilterCheckResult* pResult, LootFilterString tName);   // 0x0000000140325F80
// iblis: differs the same object under the type this unit uses
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same object under the type this unit uses

struct Control;

// The error label under the name box.
struct ErrorLabel_140CF2430
{
    char pad000[0x57A];
    bool inactive;                          // 0x57A
    char pad57B[0xA08 - 0x57B];
    char tText[0x28];                       // 0xA08
};

struct NameBox_140CF2430
{
    char pad000[0x558];
    LootFilterString tName;                 // 0x558
};

struct Screen_140CF2430
{
    char pad000[0x3E8];
    NameBox_140CF2430* pNameBox;            // 0x3E8
    ErrorLabel_140CF2430* pError;           // 0x3F0
    bool bNameValid;                        // 0x3F8
};

inline void ShowResult(Screen_140CF2430* pThis, const LootFilterCheckResult* pResult)
{
    ErrorLabel_140CF2430* pError = pThis->pError;
    if (!pResult->bError)
    {
        pError->inactive = false;
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(reinterpret_cast<Control*>(pError)));
        pThis->bNameValid = true;
    }
    else
    {
        sub_0000000140069E00(pError->tText, pResult->pData, pResult->nLength);
        pError = pThis->pError;
        pError->inactive = true;
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(reinterpret_cast<Control*>(pError)));
        pThis->bNameValid = false;
    }
}

// Checks the typed name, when the screen has its name box and error label: hides the label and marks the name valid
// when it is fine, otherwise shows the label with the reason and marks it invalid.
// 0x0000000140CF2430
void sub_0000000140CF2430(Screen_140CF2430* pThis)
{
    if (!pThis->pError || !pThis->pNameBox)
        return;
    const LootFilterString* pName = &pThis->pNameBox->tName;
    LootFilterCheckResult tResult;
    sub_0000000140325F80_CheckName(&tResult, { pName->pData, pName->nLength });
    ShowResult(pThis, &tResult);
    if (tResult.bError && tResult.nCapacity >= 0)
    {
        char* pData = tResult.pData;
        LootFilterAllocator* pAllocator = reinterpret_cast<LootFilterAllocator*>(sub_0000000140BB4BD0());
        pAllocator->pVTable->pfFree(pAllocator, pData);
    }
}
