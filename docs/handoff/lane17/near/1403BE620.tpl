struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                   // 0x10
    unsigned short nAimY;                   // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_1403BE620
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    char p3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    AiControl_1403BE620* pAiControl;     // 0x38
};
struct ItemRecord_1403BE620
{
    char p00[0x1C];
    int nFlag;                              // 0x1C
    char p20[0xC0];
    void* pData;                            // 0xE0
};
struct ItemStats_1403BE620
{
    char p00[0x1C];
    unsigned int nFlags;                    // 0x1C
    char p20[0x58];
    ItemRecord_1403BE620* pRecord;       // 0x78
};
struct ItemLinks_1403BE620
{
    char p00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char p00[0xA0];
    ItemLinks_1403BE620 tLinks;          // 0xA0
};
struct D2InventoryStrc
{
    int nStamp;                             // 0x00
    char p04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    union { D2MonsterDataStrc* pMonsterData; D2ItemDataStrc* pItemData; }; // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
    char p040[0x48];
    ItemStats_1403BE620* pItemStats;                // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x4];
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
};

D2UnitStrc* sub_0000000140365500(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nType, int bIncludeDead);   // 0x0000000140365500
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue);   // 0x00000001403632B0
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
void sub_00000001403757F0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
int sub_0000000140256210(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_0000000140363DA0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet);   // 0x0000000140363DA0
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_0000000140252850(unsigned char nVersion, ItemStats_1403BE620* pStatList);   // 0x0000000140252850
void sub_0000000140254D30(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int bEnable);   // 0x0000000140254D30
void sub_00000001403649A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403649A0
void sub_000000014039E800(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014039E800
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline AiControl_1403BE620* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline void ClearOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        AiControl_1403BE620* pControl = GetAiControl(pUnit);
        pControl->nOwnerId = -1;
        pControl->nFlags &= 0xFFFC;
        pControl->nOwnerType = 1;
        pControl->pGame = pGame;
    }
}

inline ItemLinks_1403BE620* GetLinks(D2UnitStrc* pItem)
{
    if (!pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tLinks;
}

inline D2UnitStrc* GetNext(ItemLinks_1403BE620* pLinks)
{
    if (!pLinks)
        return nullptr;
    return pLinks->pNextItem;
}

inline D2UnitStrc* GetNextItem(D2UnitStrc* pItem)
{
    {{if (!pItem->pItemData)
        return nullptr;
    ItemLinks_1403BE620* pLinks = &pItem->pItemData->tLinks;
    if (!pLinks)
        return nullptr;
    return pLinks->pNextItem;||D2ItemDataStrc* pData = pItem->pItemData;
    if (pData)
    {
        ItemLinks_1403BE620* pLinks = &pData->tLinks;
        if (pLinks)
            return pLinks->pNextItem;
    }
    return nullptr;||return GetNext(GetLinks(pItem));}}
}

inline void RemoveFromRoom(D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit)
{
    sub_000000014023CB20(pRoom, 1, pUnit->id);
}

inline void ToggleItem(D2UnitStrc* pOwner, D2UnitStrc* pItem)
{
    ItemStats_1403BE620* pStats = pItem->pItemStats;
    if (pStats && pStats->pRecord && pStats->pRecord->nFlag < 0)
    {
        const int bEnable = !((pStats->nFlags >> 30) & 1);
        if (pStats->pRecord->pData)
        {
            sub_0000000140252850(pItem->tableIndex, pStats);
            sub_0000000140254D30(pOwner, pItem, bEnable);
        }
    }
}

// Brings a player's dead hired helper back to life beside the player, in place of any helper there is now.
// 0x00000001403BE620
void sub_00000001403BE620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    if (!pPet |\
| !pPlayer)
        return;
    D2UnitStrc* pOld = sub_0000000140365500(pGame, pPlayer, 7, 0);
    if (pOld)
    {
        ClearOwner(pGame, pOld);
        sub_00000001403632B0(pGame, pPlayer, pOld->id, 0);
        {{const int nOldId = pOld->id;
        sub_000000014023CB20(UNITS_GetRoom(pOld), 1, nOldId);||const int nOldId = pOld->id;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOld);
        sub_000000014023CB20(pRoom, 1, nOldId);||RemoveFromRoom(UNITS_GetRoom(pOld), pOld);||sub_000000014023CB20(UNITS_GetRoom(pOld), 1, pOld->id);}}
        sub_00000001403757F0(pGame, pOld);
    }
    sub_000000014027F320(pPet, 1);
    sub_0000000140254410(pPet, 6, sub_0000000140256210(pPet), 0);
    sub_0000000140363DA0(pGame, pPlayer, pPet);
    sub_00000001404367B0(pGame, pPet, nullptr, pPlayer->nNode);
    sub_000000014029D1C0(pPet, 1, 0);
    sub_000000014029D1C0(pPet, 107, 0);
    sub_000000014029D1C0(pPet, 154, 0);
    pPet->dwFlagEx |= 0x402000E;
    pPet->secondaryFlags &= ~0x40000;
    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pPet));
    if (pInventory && pInventory->nStamp == 0x1020304)
    {
        for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem && pItem->dwUnitType == 4;)
        {
            D2UnitStrc* pNext = GetNextItem(pItem);
            ToggleItem(pPet, pItem);
            pItem = pNext;
        }
    }
    sub_00000001403649A0(pGame, pPlayer, GetX(pPlayer), GetY(pPlayer));
    sub_000000014039E800(pGame, pPlayer);
}
