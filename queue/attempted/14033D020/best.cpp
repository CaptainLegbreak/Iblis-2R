// Finds a unit by type and id; an item that the unit itself holds (on its cursor or in its inventory) is never in the way.
// Otherwise both units have to be in the same act, and the answer comes from 0x14033CF90 for the found unit's position.
// Returns 1 when the unit is not found or is in another act.

struct D2GameStrc;
struct D2UnitStrc;
struct D2ItemExtraDataStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemExtraDataStrc pExtraData;         // 0xA0
};
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0x17D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x28];
    D2UnitStrc* pCursorItem;                // 0x40
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
void* sub_000000014027D6D0(D2UnitStrc* pUnitArg);   // 0x000000014027D6D0
// iblis: differs record type spelled by this unit
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
int sub_000000014033CF90(D2UnitStrc* pUnit, unsigned short nX, unsigned short nY);   // 0x000000014033CF90

inline D2InventoryStrc* GetInventory(D2UnitStrc* pUnit)
{
    return (D2InventoryStrc*)sub_000000014027D6D0(pUnit);
}
inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return nullptr;
    D2ItemExtraDataStrc* pExtra = &pItemData->pExtraData;
    if (!pExtra)
        return nullptr;
    return pExtra->pNextItem;
}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem;
    return nullptr;
}
inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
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
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// 0x000000014033D020
int sub_000000014033D020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnitType, int nUnitId)
{
    D2UnitStrc* pTarget = sub_00000001403772D0(pGame, nUnitType, nUnitId);
    if (!pTarget)
        return 1;

    if (nUnitType == 4)
    {
        D2InventoryStrc* pInventory = GetInventory(pUnit);
        if (pInventory)
        {
            int nFound = 0;
            if (pInventory->dwSignature == 0x1020304)
            {
                if (pTarget == pInventory->pCursorItem)
                    nFound = 1;
                for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; pItem = INVENTORY_GetNextItem(pItem))
                {
                    if (pTarget == INVENTORY_UnitIsItem(pItem))
                        ++nFound;
                }
            }
            if (nFound)
                return 0;
        }
    }

    const int nUnitLevel = GetLevelId(UNITS_GetRoom(pUnit));
    const int nTargetLevel = GetLevelId(UNITS_GetRoom(pTarget));
    const unsigned char nVersion = GetVersion(pUnit);
    if (DATATBLS_GetActFromLevel(nVersion, nUnitLevel) != DATATBLS_GetActFromLevel(nVersion, nTargetLevel))
        return 1;

    const int nX = UNITS_GetXPosition(pTarget);
    const int nY = UNITS_GetYPosition(pTarget);
    return sub_000000014033CF90(pUnit, nX, nY);
}
