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
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same object under the type this unit uses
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
struct Widget
{
    char unk0x000[0x57A];
    bool bDisabled;                         // 0x57A
    char unk0x57B[0x48D];
    String_140035890 tTooltip;              // 0xA08

    void SetTooltip(const String_140035890& tText) { sub_0000000140069E00(&tTooltip, tText.pData, tText.nSize); }
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Table_140CCB870;
struct Entry_140CCB870;
struct Element_1400964F0
{
    char unk0x00[0x108];
};
void sub_00000001400964F0(Element_1400964F0* pFirst, Element_1400964F0* pLast);   // 0x00000001400964F0

// A loot filter as it is read: its rules and its name.
struct LootFilter_140CB3FB0
{
    struct Rules
    {
        Element_1400964F0* pData;           // 0x00
        unsigned long long nSize;           // 0x08
        long long nCapacity;                // 0x10
        __forceinline Rules() : pData(nullptr), nSize(0), nCapacity(0) {}
        __forceinline ~Rules()
        {
            sub_00000001400964F0(pData, pData + nSize);
            if (nCapacity >= 0)
            {
                Element_1400964F0* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
        }
    } tRules;
    struct Name
    {
        char* pData;                        // 0x18
        unsigned long long nSize;           // 0x20
        long long nCapacity;                // 0x28
        char aBuffer[16];                   // 0x30
        __forceinline Name()
        {
            nSize = 0;
            pData = aBuffer;
            nCapacity = 0x800000000000000Full;
            pData[0] = '\0';
        }
        __forceinline ~Name()
        {
            if (nCapacity >= 0)
            {
                char* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
        }
    } tName;

    __forceinline LootFilter_140CB3FB0() {}
};
struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x40];
};
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
bool sub_00000001407C8A30(Object_00000001407C68F0* pJson, const char* szText, unsigned long long nLength, const char* szPath);   // 0x00000001407C8A30
// iblis: differs the same object under the type this unit uses
bool sub_0000000140187600(Object_00000001407C68F0* pJson, LootFilter_140CB3FB0* pFilter);   // 0x0000000140187600
struct Panel_140CB3FB0
{
    char unk0x000[0x1A8];
    Table_140CCB870** ppProfiles;           // 0x1A8
    const char* pText;                      // 0x1B0
    unsigned long long nText;               // 0x1B8
    char unk0x1C0[0x20];
    Widget* pImport;                        // 0x1E0
};
struct Table_140CCB870
{
    Entry_140CCB870* sub_000000014013F6E0(const LootFilter_140CB3FB0::Name* pKey);   // 0x000000014013F6E0
};

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_14066E050::sub_000000014066E050((Known_14066E050::Control*)(pButton));
    else
        Known_14066E0F0::sub_000000014066E0F0((Known_14066E0F0::Control*)(pButton));
}

inline bool ReadFilter(const Panel_140CB3FB0* pThis, LootFilter_140CB3FB0* pFilter)
{
    bool bRead = false;
    Object_00000001407C68F0 tJson;
    if (sub_00000001407C8A30(&tJson, pThis->pText, pThis->nText, "unknown file"))
        bRead = sub_0000000140187600(&tJson, pFilter);
    return bRead;
}

// Checks the loot filter that was pasted in: it can be imported when it can be read and its name is new.
// 0x0000000140CB3FB0
void sub_0000000140CB3FB0(Panel_140CB3FB0* pThis)
{
    if (!pThis->nText)
    {
        SetDisabled(pThis->pImport, true);
        pThis->pImport->SetTooltip(String_140035890(g_00000001415F6C40, 0));
    }
    else
    {
        LootFilter_140CB3FB0&& tFilter = LootFilter_140CB3FB0();
        String_140035890 tText;
        if (!ReadFilter(pThis, &tFilter))
        {
            const char* szText = Localize({ "LootFilterInvalidJsonTooltip", 28 });
            sub_0000000140069E00(&tText, szText, *szText ? strlen(szText) : 0);
        }
        else if ((*pThis->ppProfiles)->sub_000000014013F6E0(&tFilter.tName))
        {
            const char* szName = tFilter.tName.pData;
            const char* szFormat = Localize({ "LootFilterProfileNameDuplicate", 30 });
            sub_000000014005EDE0(&tText, szFormat, szName);
        }
        else
        {
            SetDisabled(pThis->pImport, false);
            return;
        }
        pThis->pImport->SetTooltip(tText);
        SetDisabled(pThis->pImport, true);
    }
}
