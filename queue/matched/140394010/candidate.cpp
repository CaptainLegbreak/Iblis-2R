#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char p08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char p44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2StatListStrc
{
    char p000[0x1C];
    int dwFlags;                            // 0x01C
    char p020[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char p010[0x78];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x34];
    D2UnitStrc* pRoomNext;                  // 0x160
    char p168[0x55];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char p04[0x3C];
    D2UnitStrc* pCursorItem;                // 0x40
};
struct D2ObjectsTxt
{
    char p000[0x85];
    unsigned char nSelectable[8];           // 0x085
    char p08D[0xD1];
    unsigned char nOperateFn;                // 0x15E
    char p15F[0x9];
};
static_assert(sizeof(D2ObjectsTxt) == 0x168, "the record");
struct D2DataTablesStrc
{
    char p0000[0x298];
    int nStatesTxtRecordCount;              // 0x0298
    char p029C[0x128C];
    D2ObjectsTxt* pObjectsTxt;              // 0x1528
    unsigned long long nObjectsTxtRecordCount;   // 0x1530
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object under the type this unit uses
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit, D2UnitStrc* pOther, int nMask);   // 0x000000014023C470
int sub_00000001402817F0(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402817F0
int sub_0000000140393F20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x0000000140393F20

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nVersion, unsigned int nId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    D2_ASSERT(static_cast<unsigned int>(nId) < pDataTables->nObjectsTxtRecordCount);
    return &pDataTables->pObjectsTxt[static_cast<unsigned int>(nId)];
}

inline D2UnitStrc* DUNGEON_GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}

inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

inline void DUNGEON_GetAdjacentRooms(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc**& ppRooms, unsigned int& nRooms)
{
    D2_ASSERT(pRoom);
    nRooms = pRoom->nNumRooms;
    ppRooms = pRoom->ppRoomList;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}

inline bool UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1u << (nState & 31));
}

// States belong to players, monsters and missiles only.
inline int UNITS_HasState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    return STATES_CheckState(pUnit, nState);
}

inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}

// Has the unit use the object with the given id, when it is near enough and nothing keeps it from it.
// 0x0000000140394010
int sub_0000000140394010(D2GameStrc* pGame, D2UnitStrc* pUnit, int nObjectId, int nItemId, bool bTestCollision)
{
    D2ActiveRoomStrc** ppRooms = nullptr;
    unsigned int nRooms = 0;
    DUNGEON_GetAdjacentRooms(UNITS_GetRoom(pUnit), ppRooms, nRooms);
    D2UnitStrc* pObject = nullptr;
    for (unsigned int i = 0; i < nRooms && !pObject; ++i)
    {
        for (D2UnitStrc* pOther = DUNGEON_GetFirstUnit(ppRooms[i]); pOther && !pObject; pOther = UNITS_GetRoomNext(pOther))
        {
            if (UNITS_GetUnitType(pOther) == 2 && UNITS_GetUnitId(pOther) == nObjectId)
                pObject = pOther;
        }
    }
    if (!pObject)
        return 1;
    D2ObjectsTxt* pObjectsTxt = DATATBLS_GetObjectsTxtRecord(pGame->nItemsTxtVersion, pObject->dwClassId);
    if (!pObjectsTxt)
        return 1;
    // both halves of the check are in the Debug program; the second one decides where the assert's block goes
    D2_ASSERT(static_cast<unsigned int>(pObject->mode) < 8 && static_cast<unsigned int>(pObject->mode) >= 0);
    if (pObject->dwClassId != 0x231)
    {
        if (static_cast<unsigned int>(sub_00000001402817F0(pObject, pUnit)) > 50)
            return 1;
        if (!(pObject->dwFlagEx & 2))
            return 1;
        if (!pObjectsTxt->nSelectable[static_cast<unsigned int>(pObject->mode)])
            return 1;
        if (UNITS_HasState(pUnit, 54) || UNITS_IsDead(pUnit))
            return 1;
        if (INVENTORY_GetCursorItem(sub_0000000140236970(pUnit)) && pObjectsTxt->nOperateFn != 25)
            return 1;
    }
    if (bTestCollision && UNITS_TestCollisionBetweenInteractingUnits(pUnit, pObject, 0x804))
        return 1;
    D2UnitStrc* pItem = INVENTORY_GetCursorItem(sub_0000000140236970(pUnit));
    if ((pItem && pItem->dwUnitId != nItemId) || (!pItem && nItemId != -1))
        return 1;
    return sub_0000000140393F20(pGame, pUnit, pObject);
}
