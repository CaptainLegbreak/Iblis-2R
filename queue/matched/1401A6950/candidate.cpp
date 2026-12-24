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
    char unk0x57B[0x48D];
    String_1400357E0 tTooltip;              // 0xA08

    void SetTooltip(const String_1400357E0& tText) { AssignText(&tTooltip, tText.pData, tText.nSize); }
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
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct StatRecord;
struct StatList;
struct Unit
{
    char unk0x000[0x88];
    StatList* stats;                        // 0x088
    char unk0x090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
bool sub_00000001401A79E0(Widget* root);   // 0x00000001401A79E0
bool sub_00000001401A9560(Widget* root);   // 0x00000001401A9560
void* sub_00000001401A9400(bool bScaled);   // 0x00000001401A9400
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_00000001401635F0(char* szBuffer, const char* szFormat, ...);   // 0x00000001401635F0
struct Items_1401A6950
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit is set when the storage is not owned
};
struct Array_1401A97E0;
void sub_00000001401A97E0(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0
struct Array_14013E9E0;
int sub_000000014013E9E0(Array_14013E9E0* pArray);   // 0x000000014013E9E0
struct Inventory;
struct Storage;
struct Array_1400850D0;
struct PointerArray_285B30;
void sub_00000001401A59D0(Widget* pPanel);   // 0x00000001401A59D0
struct Panel_1401A8280;
void sub_00000001401A8280(Panel_1401A8280* pPanel);   // 0x00000001401A8280
void sub_00000001401A5AD0(Widget* pPanel);   // 0x00000001401A5AD0

struct OldArray
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    OldArray(const OldArray&);
    __forceinline ~OldArray()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct PlayerArray
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline PlayerArray() {}
    __forceinline void Clear()
    {
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
    }
    __forceinline void Take(OldArray&& tOther) { sub_00000001401A97E0(reinterpret_cast<Array_1401A97E0*>(this), reinterpret_cast<Array_1401A97E0*>(&tOther)); }
    __forceinline PlayerArray(OldArray&& tOther) : pData(nullptr), nCount(0), nCapacity(0) { Take(static_cast<OldArray&&>(tOther)); }
    __forceinline PlayerArray(void* pOther) : pData(nullptr), nCount(0), nCapacity(0) { sub_00000001401A97E0(reinterpret_cast<Array_1401A97E0*>(this), reinterpret_cast<Array_1401A97E0*>(pOther)); }
    __forceinline ~PlayerArray()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pData);
    }
};
Array_1400850D0* sub_000000014023EA80(Array_1400850D0* out, Inventory* inv);   // 0x000000014023EA80
// iblis: differs the third parameter is only the callee's cursor; nothing is passed for it
PointerArray_285B30* sub_000000014023EB70(PointerArray_285B30* self, Storage* source);   // 0x000000014023EB70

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

__forceinline void SetText(TextBoxWidget* pTextBox, const char* szText)
{
    AssignText(&pTextBox->tText, szText, *szText ? strlen(szText) : 0);
    pTextBox->sub_0000000140607800();
}
inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStatId, unsigned short nLayer)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, reinterpret_cast<StatRecord*>(pRecord));
}
struct RawArray
{
    void** pData;
    unsigned long long nCount;
    unsigned long long nCapacity;
};
inline int Assign(PlayerArray* pTo, void* pFrom)
{
    sub_00000001401A97E0(reinterpret_cast<Array_1401A97E0*>(pTo), reinterpret_cast<Array_1401A97E0*>(pFrom));
    return 0;
}
inline void FreeOld(int, RawArray* pOld)
{
    if (!(pOld->nCapacity & 0x8000000000000000ull))
    {
        void* pData = pOld->pData;
        sub_0000000140B3AC60()->Free(pData);
        pOld->pData = nullptr;
    }
}
inline int GetSharedGold(PlayerArray* pStashes, Widget* pThis, RawArray& tFirst, RawArray& tSecond)
{
    if (sub_00000001401A9560(pThis))
    {
        pStashes->Clear();
        FreeOld(Assign(pStashes, sub_000000014023EB70(reinterpret_cast<PointerArray_285B30*>(&tFirst), static_cast<Storage*>(GetPlayerData(sub_000000014006B290(g_PlayerIndex))))), &tFirst);
    }
    else
    {
        sub_000000014006B290(g_PlayerIndex);
        Inventory* pInventory = static_cast<Inventory*>(GetPlayerData(sub_000000014006B290(g_PlayerIndex)));
        pStashes->Clear();
        FreeOld(Assign(pStashes, sub_000000014023EA80(reinterpret_cast<Array_1400850D0*>(&tSecond), pInventory)), &tSecond);
    }
    return sub_000000014013E9E0(reinterpret_cast<Array_14013E9E0*>(pStashes));
}

// Shows the gold of the stash tab that is open, the most it can hold, and whether some can be taken out.
// 0x00000001401A6950
void sub_00000001401A6950(Widget* pThis)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (Widget* pMax = UI_CastWidget(UI_FindDescendantByName(pThis, "gold_max"), sub_00000001406063D0))
        SetText(reinterpret_cast<TextBoxWidget*>(pMax), static_cast<const char*>(sub_00000001401A9400(sub_00000001401A79E0(pThis) == 1)));
    int nShown;
    RawArray tFirst;
    {
        RawArray tSecond;
        int nGold = 0;
        if (!sub_00000001401A79E0(pThis))
        {
            if (pPlayer)
                nGold = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
        }
        else if (sub_00000001401A79E0(pThis) == 1)
        {
            PlayerArray tStashes;
            nGold = GetSharedGold(&tStashes, pThis, tFirst, tSecond);
        }
        nShown = nGold >= 0 ? nGold : 0;
        if (Widget* pAmount = UI_CastWidget(UI_FindDescendantByName(pThis, "gold_amount"), sub_00000001406063D0))
        {
            char szGold[24];
            sub_00000001401635F0(szGold, "%u", nShown);
            SetText(reinterpret_cast<TextBoxWidget*>(pAmount), szGold);
        }
    }
    if (Widget* pWithdraw = UI_CastWidget(UI_FindDescendantByName(pThis, "gold_withdraw"), sub_00000001405FC760))
    {
        pWithdraw->SetTooltip(String_1400357E0(Localize({ "disabledGoldWithdraw", 20 })));
        if (nShown == 0)
            SetDisabled(pWithdraw, true);
        else
            SetDisabled(pWithdraw, false);
    }
    sub_00000001401A59D0(pThis);
    sub_00000001401A8280(reinterpret_cast<Panel_1401A8280*>(pThis));
    sub_00000001401A5AD0(pThis);
    UpdateChildren(pThis);
}
