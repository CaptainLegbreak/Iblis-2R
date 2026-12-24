#include "D2Assert.h"
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
    D2PathPointStrc() {}
    D2PathPointStrc(unsigned short x, unsigned short y) : X(x), Y(y) {}
};
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct D2UnitStrc;
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor (0x140243430).
    ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }

    ItemPosition(int nItemMode, int nItemPage)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        *(unsigned int*)&tPoint = 0;
        nBodyLoc = 0;
        for (int nOnce = 1; nOnce; --nOnce) {}
    }

    ItemPosition(int nItemMode, int nItemPage, D2PathPointStrc tItemPoint, int nItemLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint = tItemPoint;
        nBodyLoc = nItemLoc;
    }

    // Where the item is now.
    ItemPosition(D2UnitStrc* pItem);
};
struct D2UnitStrc;
struct ItemLinks
{
    void* pOwner;                           // 0x00
    D2UnitStrc* pPrevious;                  // 0x08
    D2UnitStrc* pNext;                      // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0x06];
    unsigned char nPrevPage;                // 0x5C
    char unk0x5D[0x3F];
    unsigned char b9C;                      // 0x9C
    char unk0x9D[0x03];
    ItemLinks tLinks;                       // 0xA0
};
struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    int unk0x08;
    int unk0x0C;
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x22];
    unsigned short nCursorWord;             // 0x0B2
    char unk0x0B4[0x04];
    void* pSoundUnit;                       // 0x0B8
    char unk0x0C0[0x64];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

int sub_00000001402F1B50(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x00000001402F1B50
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct Record_140214DE0
{
    char unk0x000[0x1BD];
    unsigned char b1BD;                     // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x0C];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x28];
    void* pCursorItem;                      // 0x40
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
unsigned char sub_00000001402D7880(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402D7880
// non-original: the link had seen that it keeps none of the addresses it gets.
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D7C70(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nArg3, const ItemPosition* pPosition, bool bArg5);   // 0x00000001402D7C70
bool sub_00000001402D8E20(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402D8E20
D2UnitStrc* sub_00000001402D8F30(D2UnitStrc* pUnit, int nClassId);   // 0x00000001402D8F30
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nPrevPage = nPage;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline bool IsGridPosition(const ItemPosition* p)
{
    if (p->nMode == 0 && p->nBodyLoc == 0 && p->tPoint.X < 16 && p->tPoint.Y < 16)
        return true;
    return false;
}

inline bool IsLowPosition(const ItemPosition* p)
{
    if (p->nMode == 1 && p->nPage == 255 && (p->nBodyLoc >= 1 && p->nBodyLoc <= 10) && p->tPoint.Y == 0 && p->tPoint.X == p->nBodyLoc)
        return true;
    return false;
}

inline bool IsHighPosition(const ItemPosition* p)
{
    if (p->nMode == 1 && p->nPage == 255 && (p->nBodyLoc >= 11 && p->nBodyLoc <= 12) && p->tPoint.Y == 0 && p->tPoint.X == p->nBodyLoc)
        return true;
    return false;
}

static __declspec(noinline) bool sub_0000000140243450(const ItemPosition* pPosition)   // 0x0000000140243450
{
    if (pPosition->nMode == 4)
    {
        if (pPosition->nPage == 255 && pPosition->nBodyLoc == 0 && pPosition->tPoint.Y == 0 && pPosition->tPoint.X == 0)
            return true;
        return false;
    }
    if (pPosition->nMode == 2)
    {
        if (pPosition->nPage == 255 && pPosition->nBodyLoc == 0 && pPosition->tPoint.Y == 0 && pPosition->tPoint.X < 16)
            return true;
        return false;
    }
    if (pPosition->nPage == 0)
        return IsGridPosition(pPosition);
    if (pPosition->nPage == 3)
        return IsGridPosition(pPosition);
    if (pPosition->nPage == 4)
        return IsGridPosition(pPosition);
    if (pPosition->nBodyLoc < 11)
        return IsLowPosition(pPosition);
    return IsHighPosition(pPosition);
}

__forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nInvPage;
    }
    return 0xFF;
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->nBodyLoc;
    }
    return 0;
}

__forceinline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = pItem->mode;
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = (unsigned short)UNITS_GetX(pItem);
    tPoint.Y = (unsigned short)UNITS_GetY(pItem);
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}

inline ItemLinks* ITEMS_GetLinks(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? &pItem->pItemData->tLinks : nullptr;
}

inline D2UnitStrc* ITEMS_GetNextItem(D2UnitStrc* pItem)
{
    ItemLinks* pLinks = ITEMS_GetLinks(pItem);
    return pLinks ? pLinks->pNext : nullptr;
}

inline D2UnitStrc* INVENTORY_GetFirstItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}

// The first item of this class that the unit has, or nullptr.
__forceinline D2UnitStrc* UNITS_FindItemOfClass(D2UnitStrc* pUnit, int nClassId)
{
    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem((Inventory*)sub_0000000140236970(pUnit)); pItem; pItem = ITEMS_GetNextItem(pItem))
        if (nClassId == pItem->dwClassId)
            return pItem;
    return nullptr;
}

inline void UNITS_PlayOwnSound(D2UnitStrc* pUnit, unsigned short nSound)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundUnit = nullptr;
    pUnit->nCursorWord = nSound;
    sub_0000000140262540(pUnit);
    pUnit->dwFlags |= 0x400;
}

// Puts an item of the player's, or of someone they trade with, on a stack of its kind that another player has.
// 0x00000001402F6E20
int sub_00000001402F6E20(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId, int nOwnerId, unsigned int nPoint, int bTrade)
{
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, 0, nTargetId);
    if (!pTarget)
        return 1;
    D2UnitStrc* pSource = pPlayer;
    int nItemGUID = nItemId;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    if (!pItem)
        return 1;
    if (!sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId)->b1BD)
        return 1;

    const int nClassId = pItem->dwClassId;
    ItemPosition tFrom(pItem);
    ItemPosition tTo(0, 4);
    const unsigned char nLevel = sub_00000001402D7880(pGame, pPlayer);
    if (!sub_0000000140243450(&tTo))
        return 1;
    if (!sub_00000001402D7C70(pGame, pTarget, nLevel, &tTo, false))
        return 1;

    if (bTrade)
    {
        pSource = SUNIT_GetServerUnit(pGame, 0, nOwnerId);
        switch (sub_00000001402F1B50(nullptr /* never read; the original value isn't known */, pPlayer, pSource, 0xFF, true))
        {
        case 1:
        case 2:
        case 4:
            return 1;
        }
        tFrom = ItemPosition(0, 4, MakePoint(nPoint), 0);
    }

    D2UnitStrc* pOld = UNITS_FindItemOfClass(pTarget, nClassId);
    D2UnitStrc* pFull = UNITS_FindItemOfClass(pTarget, nClassId);
    if (pOld && pFull && pFull->pItemData->b9C >= 99)
    {
        UNITS_PlayOwnSound(pPlayer, 20);
        return 0;
    }
    if (!sub_00000001402D8700(pSource, nullptr, &tFrom, nullptr, &nItemGUID, 0, 1, false))
        return 1;

    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    ITEMS_SetPrevPage(pItem, (unsigned char)tFrom.nPage);
    SUNIT_MoveItem(pGame, pSource, pItem, 0x20, 4, tFrom);
    ITEMS_SetPrevPage(pItem, 0);
    if (!pOld)
    {
        D2_ASSERT(pItem->pItemData);
        D2_ASSERT(pItem->pItemData->b9C == 0);
        pItem->pItemData->b9C = 0;
        if (!sub_00000001402D8E20(pTarget, pItem))
            return 1;
    }
    D2UnitStrc* pStack = sub_00000001402D8F30(pTarget, nClassId);
    if (!pStack)
    {
        sub_00000001402D13C0(pSource, &tTo, &nItemGUID, 1, false);
        return 1;
    }
    if (pOld)
        sub_00000001402E4020(pGame, pItem);

    pStack->secondaryFlags |= 4;
    SUNIT_MoveItem(pGame, pTarget, pStack, 0x2000, 2, ItemPosition(0, 4));
    pStack->secondaryFlags &= ~4u;
    sub_0000000140262540(pSource);
    SUNIT_SetUpdate(pSource);
    sub_0000000140262540(pTarget);
    SUNIT_SetUpdate(pTarget);
    return 0;
}
