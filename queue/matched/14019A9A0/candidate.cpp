#include "D2Assert.h"
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x3C];
    struct D2UnitStrc* pCursorItem;         // 0x40
};
struct D2ItemExtraDataStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
};
struct D2ItemDataStrc
{
    char unk0x00[0x55];
    unsigned char nPage;                    // 0x55
    char unk0x56[0xA0 - 0x56];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct UnitHashTable_140067470
{
    D2UnitStrc* aUnits[128];                // 0x000
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001400AE530(D2UnitStrc* pUnit);   // 0x00000001400AE530
struct BeltShift_1400AC3B0
{
    int aIds[3];                            // 0x00
    int aFrom[3];                           // 0x0C
    int aTo[3];                             // 0x18
    unsigned int nSlot;                     // 0x24
    int nItem;                              // 0x28

    BeltShift_1400AC3B0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x00000001400AC3B0
};
int sub_00000001400AE610(D2UnitStrc* p);   // 0x00000001400AE610

struct Widget_14019A9A0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78(); virtual void Slot80(); virtual void Slot88();
    virtual void Slot90(); virtual void Slot98(); virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0(); virtual void SlotB8();
    virtual D2UnitStrc* GetHoveredItem();   // vtable +0xC0
    char unk0x08[0x5C4 - 0x08];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

struct Node_140138B30
{
    Node_140138B30* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140138B30
{
    unsigned long long nBuckets;                // 0x00
    Node_140138B30** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Whether the hash set holds the 64-bit key.
// 0x0000000140138B30
static __declspec(noinline) bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

struct HashMap_1401406C0;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Settings_077F30
{
    char a00[0x5C];
    unsigned char nMode;                    // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
D2UnitStrc* sub_000000014013CE60();   // 0x000000014013CE60
void sub_000000014013CEE0();   // 0x000000014013CEE0
bool sub_000000014013EB00(D2UnitStrc* pUnit);   // 0x000000014013EB00
int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey);   // 0x00000001401406C0
void* sub_00000001401396C0(D2UnitStrc* pItem, bool b);   // 0x00000001401396C0
// iblis: differs this unit declares it on its own view of the same types
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
int sub_000000014023F460(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001401211C0(void* pUnused, int nItem, int nSlot, int nOwnerId, int nPosition, unsigned char nPage, const int* pIds, const int* pFrom, const int* pTo);   // 0x00000001401211C0
// iblis: differs this unit declares it on its own view of the same types
int sub_00000001400AC000(D2UnitStrc* pItem);   // 0x00000001400AC000
// iblis: differs this unit declares it on its own view of the same types
char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit declares it on its own view of the same types
bool sub_00000001400C0520(void* pDesc, void* pUnused, void* pOwner);   // 0x00000001400C0520
// iblis: differs this unit declares it on its own view of the same types
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

static __forceinline bool GAME_IsClassic() { const Settings_077F30* p = g_0000000141D22448; return p ? p->nMode == 1 : false; }
// The game's own optional int: assignment copies and swaps, as in the Debug build.
struct OptionalInt_14019A9A0
{
    int nValue;                             // 0x00
    bool bSet;                              // 0x04
    __forceinline OptionalInt_14019A9A0() : bSet(false) {}
    __forceinline OptionalInt_14019A9A0(const int& n) : bSet(true) { nValue = n; }
    __forceinline OptionalInt_14019A9A0(const OptionalInt_14019A9A0& t) : bSet(t.bSet) { if (bSet) nValue = t.nValue; }
    __forceinline ~OptionalInt_14019A9A0() { Reset(); }
    __forceinline void Reset() { bSet = false; }
    __forceinline void Swap(OptionalInt_14019A9A0& t)
    {
        if (bSet && t.bSet) { const int n = nValue; nValue = t.nValue; t.nValue = n; }
        else if (bSet) { t.nValue = nValue; t.bSet = true; Reset(); }
        else if (t.bSet) { nValue = t.nValue; bSet = true; t.Reset(); }
    }
    __forceinline OptionalInt_14019A9A0& operator=(const OptionalInt_14019A9A0& t) { OptionalInt_14019A9A0 tCopy(t); tCopy.Swap(*this); return *this; }
    __forceinline OptionalInt_14019A9A0& operator=(const int& n) { OptionalInt_14019A9A0 tCopy(n); tCopy.Swap(*this); return *this; }
};
static __forceinline OptionalInt_14019A9A0 GetSharedStashId()
{
    HashMap_1401406C0* const pMap = (HashMap_1401406C0*)g_0000000141E076B0;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    if (sub_0000000140138B30((const Set_140138B30*)pMap, nKey))
        return sub_00000001401406C0(pMap, nKey);
    return OptionalInt_14019A9A0();
}
static __forceinline D2UnitStrc* GetWidgetUnit(const Widget_14019A9A0* pWidget)
{
    D2UnitStrc* pOwner = nullptr;
    if (!(pWidget->nUnitId == -1 && pWidget->nUnitType == 6))
        pOwner = sub_0000000140067470(&g_0000000141DCF310[pWidget->nUnitType], pWidget->nUnitId & 0x7F, pWidget->nUnitId, pWidget->nUnitType);
    return pOwner;
}
struct Point_14019A9A0 { int nX; int nY; };
static __forceinline bool FindFreePlace(D2UnitStrc* pUnit, D2UnitStrc* pItem, unsigned char nPage, Point_14019A9A0* pPoint)
{
    D2InventoryStrc* const pInventory = sub_0000000140236970(pUnit);
    const int nGrid = sub_00000001402385C0(pUnit, nPage, !GAME_IsClassic());
    return sub_000000014023F460(pInventory, pItem, nGrid, &pPoint->nX, &pPoint->nY, nPage) != 0;
}
// The value, or n as it was set before.
static __forceinline int TakeOr(const OptionalInt_14019A9A0& t, int& n) { if (t.bSet) n = t.nValue; return n; }
static __forceinline int PackPosition(int nX, int nY) { return (unsigned short)nX | (unsigned short)nY << 16; }

// Moves the belt item under the pointer to a page of the player's things, or plays the error sound when it can't.
// 0x000000014019A9A0
void sub_000000014019A9A0(Widget_14019A9A0* pWidget, void* pPosition, unsigned char nPage)
{
    bool bMoved = false;
    D2UnitStrc* const pItem = pWidget->GetHoveredItem();
    if (pItem && !sub_00000001400AE610(pItem))
    {
        D2UnitStrc* pUnit = nullptr;
        OptionalInt_14019A9A0 tOwnerId;
        if (nPage == 4)
        {
            pUnit = sub_000000014013CE60();
            if (!pUnit)
                sub_000000014013CEE0();
            else if (sub_000000014013EB00(pUnit))
                tOwnerId = GetSharedStashId();
        }
        else
            pUnit = sub_000000014006B290(g_PlayerIndex);
        if (pUnit)
        {
            if (nPage == 0xFF)
                bMoved = sub_00000001401396C0(pItem, true) != nullptr;
            else
            {
                Point_14019A9A0 tPoint = {};
                if (FindFreePlace(pUnit, pItem, nPage, &tPoint))
                {
                    // Set before the two calls below: the original keeps -1 in one register from here on.
                    int nOwnerId = -1;
                    BeltShift_1400AC3B0 tShift(sub_0000000140236970(GetWidgetUnit(pWidget)), pItem);
                    // The first argument is the packet's id in the Debug build; the function writes it itself here.
                    sub_00000001401211C0((void*)0x5E, tShift.nItem, tShift.nSlot, TakeOr(tOwnerId, nOwnerId), PackPosition(tPoint.nX, tPoint.nY), nPage, tShift.aIds, tShift.aFrom, tShift.aTo);
                    sub_00000001400AE530(pItem);
                    SOUNDINST_PlaySound(sub_00000001400AC000(pItem), nullptr, nullptr, nullptr, false);
                    char* const pState = sub_00000001400BD800();
                    if (g_0000000141DCF25F)
                        sub_00000001400C0520(pState + 0x13F4, nullptr, pState + 0xDF40);
                    bMoved = true;
                }
            }
        }
    }
    if (!bMoved)
        SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
}
