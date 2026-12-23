// iblis: std:c++17
// Uses an item from the cursor on a target or puts it in the belt: finds the item's slot when none was given, sends the
// server the matching message (on a unit, on a belt slot or swap with the belt item there), then plays the item's
// sound and forgets the slot.
#include <optional>

struct Unit
{
    int type;                               // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
};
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

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct Grid
{
    unsigned char nWidth;                   // 0x00
    unsigned char nHeight;                  // 0x01
    char aUnk02[0x16];                      // 0x02
    Unit** slots;                           // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct GridInfo;
extern GridInfo g_BeltGridInfo;   // 0x0000000141995930
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100

struct Node_140167010
{
    Node_140167010* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140167010
{
    unsigned long long nBuckets;                // 0x00
    Node_140167010** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140167010* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140167010** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Inner_14016E920
{
    int nValue;                                      // +0x00
};

struct Value_14016E920
{
    char _unk0x00[0x10];
    Inner_14016E920* pInner;                         // +0x10
};

struct Node_14016E920
{
    Node_14016E920* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_14016E920* pValue;                         // +0x10
};

struct HashMap_14016E920
{
    unsigned long long nBuckets;                     // +0x00
    Node_14016E920** ppBuckets;                      // +0x08
};

// The bodies of the two lookups and the position, here, because the caller was compiled knowing them (LTCG keeps r10 and r11 across them).
namespace
{
// 0x0000000140167010
__declspec(noinline) bool sub_0000000140167010_impl(const Set_140167010* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

// 0x00000001401678B0
__declspec(noinline) unsigned int sub_00000001401678B0_impl(D2UnitStrc* pUnit)
{
    unsigned short nY = UNITS_GetYPosition(pUnit);
    unsigned short nX = UNITS_GetXPosition(pUnit);
    return (nY << 16) | nX;
}

// 0x000000014016E920
__declspec(noinline) int sub_000000014016E920_impl(HashMap_14016E920* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_14016E920** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_14016E920* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }

    if (!*ppLink)
        return 0;
    return (*ppLink)->pValue->pInner->nValue;
}
}

inline bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey) { return sub_0000000140167010_impl(pSet, nKey); }
inline int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey) { return sub_000000014016E920_impl(pMap, nKey); }
inline unsigned int sub_00000001401678B0(D2UnitStrc* pUnit) { return sub_00000001401678B0_impl(pUnit); }

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs takes the generic unit type used here
int sub_0000000140287520(Inventory* pInventory, Unit* pItem, int* pSlot, unsigned char nPage);   // 0x0000000140287520
bool sub_000000014016CC00(Unit* pTarget);   // 0x000000014016CC00
void sub_0000000140149270(unsigned char nMessage, int nItemId, int nTargetId, int nAction, unsigned int nValue, int nSlot);   // 0x0000000140149270
void sub_0000000140148C10(unsigned char nMessage, int nItemId, int nOtherId, int nSlot);   // 0x0000000140148C10
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId);   // 0x00000001401488E0
char* sub_00000001400D4F90();   // 0x00000001400D4F90
struct ObjectDesc_1400D7D30;
struct ObjectOwner_1400D7D30;
bool sub_00000001400D7D30(const ObjectDesc_1400D7D30* pDesc, void* pUnused, ObjectOwner_1400D7D30* pOwner);   // 0x00000001400D7D30
void sub_00000001400C5A50(D2UnitStrc* pUnit);   // 0x00000001400C5A50
int sub_00000001400C34C0(Unit* pUnit);   // 0x00000001400C34C0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

inline Unit* GetBeltItem(Inventory* pInventory, int nSlot)
{
    if (!pInventory || pInventory->signature != 0x01020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 1, (const Info*)&g_BeltGridInfo);
    if (!pGrid)
        return nullptr;
    if (nSlot < 0 || nSlot >= 16)
        return nullptr;
    return pGrid->slots[nSlot];
}

inline int GetUnitId(Unit* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->nId;
    return nId;
}

inline int GetSelectedTargetId()
{
    void* pTable = g_0000000141EF6918;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    if (sub_0000000140167010((const Set_140167010*)pTable, nKey))
        return sub_000000014016E920((HashMap_14016E920*)pTable, nKey);
    return -1;
}

// non-original: stands in for inlined byte storage the compiler dropped again (docs/MATCHING_LESSONS.md); it decides the frame.
__forceinline void DroppedBuffer_14016BCB0(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

// 0x000000014016BCB0
void sub_000000014016BCB0(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, std::optional<int>& tSlot)
{
    DroppedBuffer_14016BCB0(3);
    if (!tSlot.has_value())
    {
        int nSlot = 0;
        if (sub_0000000140287520((Inventory*)sub_000000014027D6D0(sub_0000000140073B10(g_PlayerIndex)), pItem, &nSlot, nPage))
            tSlot = static_cast<unsigned int>(nSlot);
    }
    if (tSlot.has_value())
    {
        if (nPage)
        {
            const int nTargetId = (sub_000000014016CC00(pTarget) || nAction == 4) ? GetSelectedTargetId() : -1;
            sub_0000000140149270(0x53, GetUnitId(pItem), nTargetId, nAction, sub_00000001401678B0((D2UnitStrc*)pItem), *tSlot);
            char* pState = sub_00000001400D4F90();
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30((const ObjectDesc_1400D7D30*)(pState + 0x13F4), nullptr, (ObjectOwner_1400D7D30*)(pState + 0xDF40));
        }
        else
        {
            Unit* pBeltItem = GetBeltItem((Inventory*)sub_000000014027D6D0(pTarget), *tSlot);
            if (pBeltItem)
                sub_0000000140148C10(0x25, GetUnitId(pItem), pBeltItem->nId, *tSlot);
            else
                sub_00000001401488E0(0x23, GetUnitId(pItem), *tSlot);
        }
        sub_00000001400C5A50((D2UnitStrc*)pItem);
        sub_000000014010F530(sub_00000001400C34C0(pItem), 0, 0, 0, false);
    }
    tSlot.reset();
}
