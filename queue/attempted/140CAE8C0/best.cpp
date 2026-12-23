// iblis: std:c++17
// The link knew which registers these two leave alone.
#include <cstring>
#include <emmintrin.h>
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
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
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
void sub_000000014067BB50(Widget* pObject, unsigned char nMode);   // 0x000000014067BB50
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x1A];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;   // 0x0000000140667940
};
struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* pRoomEx;                  // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[4];
    int dwUnitId;                           // 0x08
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct UI
{
    char unk0x00[0xB9];
    bool bGamepad;                          // 0x0B9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern unsigned char g_0000000141D6795D;   // 0x0000000141D6795D
// iblis: differs its low byte is tested here
int sub_0000000140132FE0(int nOwner, int nOther, int nFlag);   // 0x0000000140132FE0
struct Object_1400E8D40
{
    char unk0x00[0x48];
    int nUnitId;                            // 0x48
    char unk0x4C[0xC];
    unsigned short wLevel;                  // 0x58
};
int sub_00000001400E8D40(Object_1400E8D40* pObject);   // 0x00000001400E8D40
struct PartyRow
{
    char unk0x000[0x70];
    D2UIPointStrc tPosition;                // 0x070
    char unk0x078[0x968];
    String_140035890 tTooltip;              // 0x9E0
    String_140035890 tDisabledTooltip;      // 0xA08
    D2UIPointStrc tTooltipOffset;           // 0xA30
};
struct PartyList
{
    char unk0x00[0xD0];
    D2UIWidgetStrc* pArea;                  // 0xD0
};
struct TooltipText
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    TooltipText(const TooltipText&);
    __forceinline ~TooltipText()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct PartyPanel
{
    char unk0x000[0x168];
    D2UIPointStrc tHostileOffset;           // 0x168
    char unk0x170[8];
    D2UIPointStrc tSquelchOffset;           // 0x178
    D2UIPointStrc tLootOffset;              // 0x180
    char unk0x188[8];
    PartyList* pList;                       // 0x190
    char unk0x198[0x54];
    int nOwnLevel;                          // 0x1EC
    char unk0x1F0[0x1C];
    int nHostileLevel;                      // 0x20C
    char unk0x210[0x48];
    int nSquelchX;                          // 0x258
    int nSquelchLootX;                      // 0x25C

    TooltipText sub_0000000140CAEEC0(Object_1400E8D40* pPlayer);   // 0x0000000140CAEEC0
    TooltipText sub_0000000140CAF2E0(Object_1400E8D40* pPlayer);   // 0x0000000140CAF2E0
};

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        { WidgetType* pType = pWidget->GetType(); if ( pType) do
        {
            if (pType == pWanted)
                return pWidget;
             pType = pType->pParent;
        } while ( pType); }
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

inline bool UI_IsGamepad(const UI* pUI)
{
    if (pUI)
        return pUI->bGamepad;
    return g_0000000141EDE590 > 0.0f;
}
inline unsigned int GetLocalId()
{
    const D2UnitStrc* pLocal = sub_0000000140073B10(g_PlayerIndex);
    unsigned int nLocal = 0xFFFFFFFFu;
    if (pLocal)
        nLocal = pLocal->dwUnitId;
    return nLocal;
}
inline int CheckRelation(Object_1400E8D40* pPlayer, int nFlag)
{
    if (pPlayer)
    {
        const int nOther = pPlayer->nUnitId;

        for (int nOnce = 1; nOnce; --nOnce) {}
        return sub_0000000140132FE0((GetLocalId()), nOther, nFlag);
    }
    return 0;
}
inline bool IsPeaceful(Object_1400E8D40* pPlayer)
{
    if (pPlayer && CheckRelation(pPlayer, 8))
        return false;
    return true;
}
inline int GetLevel(const Object_1400E8D40* pPlayer)
{
    return pPlayer ? pPlayer->wLevel : 0;
}
inline bool IsInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->pRoomEx->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}
inline D2UIRectStrc GetPlace(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}
inline D2UIRectStrc GetOwnRect(const D2UIWidgetStrc* pWidget)
{
    return pWidget->tRect;
}
inline int GetTopRaw(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return 0;
    { auto r_ = GetOwnRect(pWidget).tPosition.nY; return r_; }
}
inline int GetTop(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return 0;
    const D2UIRectStrc tRect = pWidget->tRect;
    return tRect.tPosition.nY;
}
inline int GetY(D2UIRectStrc tRect)
{
    return tRect.tPosition.nY;
}
inline D2UIPointStrc MakePoint(int nX, int nY)
{
    D2UIPointStrc tPoint;
    tPoint.nX = nX;
    tPoint.nY = nY;
    return tPoint;
}
inline D2UIPointStrc MakePoint2(const D2UIPointStrc& tOffset, int nY)
{
    D2UIPointStrc tNew;
    tNew.nX = tOffset.nX;
    for (int nOnce = 1; nOnce; --nOnce) {}
    tNew.nY = nY + tOffset.nY;
    return tNew;
}
inline D2UIPointStrc MakePoint3(int nX, int nY, const D2UIPointStrc& tOffset)
{
    D2UIPointStrc tNew;
    tNew.nX = nX;
    for (int nOnce = 1; nOnce; --nOnce) {}
    tNew.nY = nY + tOffset.nY;
    return tNew;
}
inline D2UIPointStrc operator+(const D2UIPointStrc& a, const D2UIPointStrc& b)
{
    return D2UIPointStrc(a.nX + b.nX, Hold5(a.nY) + b.nY);
}
inline D2UIPointStrc Offset(D2UIPointStrc tPoint, const D2UIPointStrc& tBy)
{
    tPoint.nX += tBy.nX;
    tPoint.nY += tBy.nY;
    return tPoint;
}
inline D2UIPointStrc Offset2(D2UIPointStrc tPoint, const D2UIPointStrc& tBy)
{
    tPoint = D2UIPointStrc(tPoint.nX + tBy.nX, tPoint.nY + tBy.nY);
    return tPoint;
}
inline void Set(D2UIPointStrc& tPoint, int nX, int nY)
{
    tPoint.nX = nX;
    tPoint.nY = nY;
}
inline D2UIPointStrc Minus(const D2UIPointStrc& a, const D2UIPointStrc& b)
{
    return D2UIPointStrc(a.nX - b.nX, a.nY - b.nY);
}
inline D2UIPointStrc GetTooltipOffset(const UI* pUI, const PartyPanel* pThis, const Widget* pRow, const D2UIPointStrc& tOffset)
{
    if (!UI_IsGamepad(pUI))
    {
        int nY;
        {
            D2UIPointStrc tArea = GetPlace(pThis->pList->pArea).tPosition;
            for (int nOnce = 1; nOnce; --nOnce) {}
            nY = tArea.nY;
        }
        const int nRow = GetPlace(reinterpret_cast<const D2UIWidgetStrc*>(pRow)).tPosition.nY;
        const int nX = tOffset.nX;
        nY -= nRow;
        D2UIPointStrc tNew;
        tNew.nX = nX;
        for (int nOnce = 1; nOnce; --nOnce) {}
        nY += tOffset.nY;
        tNew.nY = nY;
        return tNew;
    }
    return D2UIPointStrc(0, 0);
}
inline void Assign(String_140035890* pString, const TooltipText& tText)
{
    AssignText(pString, tText.pData, tText.nSize);
}
inline const char* LocalizeKey(StringView tKey)
{
    return sub_00000001404C3C50(&tKey);
}
inline void SetString(String_140035890* pString, const char* szText)
{
    AssignText(pString, szText, *szText ? strlen(szText) : 0);
}

// Sets up a party row's hostile, loot and squelch buttons for a player.
// 0x0000000140CAE8C0
void sub_0000000140CAE8C0(PartyPanel* pThis, Widget* pRow, Object_1400E8D40* pPlayer)
{
    Widget* pHostile = UI_CastWidget(sub_0000000140667550(pRow, "HostileButton"), sub_000000014067B4F0);
    Widget* pLoot = UI_CastWidget(sub_0000000140667550(pRow, "LootBodyButton"), sub_000000014067B4F0);
    Widget* pSquelch = UI_CastWidget(sub_0000000140667550(pRow, "SquelchPlayerButton"), sub_000000014067B4F0);
    PartyRow* pHostileRow = reinterpret_cast<PartyRow*>(pHostile);
    PartyRow* pLootRow = reinterpret_cast<PartyRow*>(pLoot);
    sub_000000014067BB50(pHostile, IsPeaceful(pPlayer));
    if (pThis->nOwnLevel >= pThis->nHostileLevel && GetLevel(pPlayer) >= pThis->nHostileLevel && IsInTown(UNITS_GetRoom(sub_0000000140073B10(g_PlayerIndex))))
    {
        SetDisabled(pHostile, false);
        Assign(&pHostileRow->tTooltip, pThis->sub_0000000140CAEEC0(pPlayer));
    }
    else
    {
        SetDisabled(pHostile, true);
        Assign(&pHostileRow->tDisabledTooltip, pThis->sub_0000000140CAEEC0(pPlayer));
    }
    pHostileRow->tTooltipOffset = GetTooltipOffset(g_0000000141EF6910, pThis, pRow, pThis->tHostileOffset);
    if (g_0000000141D6795D & 4)
    {
        int nLoot = 0;
        if (pPlayer)
            nLoot = CheckRelation(pPlayer, 1);
        sub_000000014067BB50(pLoot, nLoot != 0);
    }
    else
    {
        pLoot->SetEnabled(false);
        pLoot->SetVisible(false);
    }
    Assign(&pLootRow->tTooltip, pThis->sub_0000000140CAF2E0(pPlayer));
    pLootRow->tTooltipOffset = GetTooltipOffset(g_0000000141EF6910, pThis, pRow, pThis->tLootOffset);
    if (!pSquelch)
        return;
    PartyRow* pSquelchRow = reinterpret_cast<PartyRow*>(pSquelch);
    sub_000000014067BB50(pSquelch, sub_00000001400E8D40(pPlayer) != 0);
    {
        String_140035890 tText;
        if (sub_00000001400E8D40(pPlayer))
            SetString(&tText, LocalizeKey({ "strParty22", 10 }));
        else
            SetString(&tText, LocalizeKey({ "strParty19", 10 }));
        AssignText(&pSquelchRow->tTooltip, tText.pData, tText.nSize);
    }
    const UI* pUI = g_0000000141EF6910;
    pSquelchRow->tTooltipOffset = GetTooltipOffset(pUI, pThis, pRow, pThis->tSquelchOffset);
    if (UI_IsGamepad(pUI))
        pSquelchRow->tPosition.nX = g_0000000141D6795D & 4 ? pThis->nSquelchLootX : pThis->nSquelchX;
}
