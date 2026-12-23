// iblis: std:c++17
#include "D2Assert.h"

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nInvPage;                 // 0x54
    unsigned char nBodyLoc;                 // 0x55
};
struct D2CoordStrc
{
    int nX;
    int nY;

    D2CoordStrc() {}
    D2CoordStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x1D];
    int bExpansion;                         // 0x124
};

struct D2ItemsTxt
{
    char unk0x00[0x1C0];
};
struct Table_1407D2F30;
struct D2DataTablesStrc
{
    char unk0x0000[0x258];
    const Table_1407D2F30* pItemsLinker;    // 0x0258
    char unk0x0260[0x1360];
    D2ItemsTxt* pItemsTxt;                  // 0x15C0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char tableIndex)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    return g_aDataTables[tableIndex].pDataTables;
}

struct D2ActiveRoomStrc;

// Where an item goes in an inventory.
struct D2InvPositionStrc
{
    int nType;                              // 0x00
    int nValue;                             // 0x04
    unsigned short wX;                      // 0x08
    unsigned short wY;                      // 0x0A
    int nC;                                 // 0x0C

    D2InvPositionStrc() {}
    D2InvPositionStrc(int nType_, int nValue_, int nX, int nY, int nC_) : nType(nType_), nValue(nValue_), wX(static_cast<unsigned short>(nX)), wY(static_cast<unsigned short>(nY)), nC(nC_) {}
};
D2InvPositionStrc* sub_000000014028A520(D2InvPositionStrc* pObject);   // 0x000000014028A520

int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
int sub_000000014032D690(D2UnitStrc* pUnit, int nLevelId);   // 0x000000014032D690
D2UnitStrc* sub_000000014032D130(D2UnitStrc* pUnit, int nItemId, D2GameStrc* pGame, int nSpawnType, int nQuality, int bNoSockets, int bNoEthereal, int nItemLevel);   // 0x000000014032D130
int sub_0000000140256330(D2UnitStrc* pUnit);   // 0x0000000140256330
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_0000000140286420(void* pInventory, D2UnitStrc* pItem, int nRecordId, int* pX, int* pY, unsigned char nPage);   // 0x0000000140286420
bool sub_000000014031A990(D2UnitStrc* pUnit, D2InvPositionStrc* pPosition, int* pItemId, int nArg4, bool bArg5);   // 0x000000014031A990
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nType, int nValue, int nC, int nXY);   // 0x00000001403923A0
void sub_000000014031C6E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bFlag);   // 0x000000014031C6E0
int sub_0000000140275A00(D2UnitStrc* pItem, D2UnitStrc* pUnit);   // 0x0000000140275A00
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void sub_000000014027E470(D2UnitStrc* pUnit, int nX);   // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc* pUnit, int nY);   // 0x000000014027E4E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pReturn, int nSize, unsigned int dwMask, unsigned int dwMoveMask, int nArg7, int nArg8, int nArg9);   // 0x00000001402ACDB0
void sub_0000000140330740(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140330740
void sub_000000014032D2F0(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032D2F0

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    const int nType = pItem->dwUnitType;
    if (nType != 4)
        return nullptr;
    return pItem->pItemData;
}
inline void ITEMS_ClearFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->dwItemFlags &= ~dwFlag;
}
inline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nBodyLoc = nBodyLoc;
}
inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nInvPage = nPage;
}

inline D2CoordStrc UNITS_GetCoords(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord;
    default:
        break;
    }
    if (pUnit->pDynamicPath)
        return D2CoordStrc(pUnit->pDynamicPath->wPosX, pUnit->pDynamicPath->wPosY);
    return D2CoordStrc(0, 0);
}

inline int UNITS_GetGUID(D2UnitStrc* pUnit)
{
    int nGuid = -1;
    if (pUnit)
        nGuid = pUnit->dwUnitId;
    return nGuid;
}

// Puts the item into the player's inventory when it fits.
inline bool PlaceItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    int nGuid = UNITS_GetGUID(pItem);
    D2InvPositionStrc tPosition;
    sub_000000014028A520(&tPosition);
    const int nRecordId = sub_000000014027F560(pUnit, 0, pGame->nItemsTxtVersion != 1);
    {
        int nX;
        int nY;
        void* pInventory = sub_000000014027D6D0(pUnit);
        if (sub_0000000140286420(pInventory, pItem, nRecordId, &nX, &nY, 0))
            { D2InvPositionStrc a[1] = { D2InvPositionStrc(0, 0, nX, nY, 0) }; tPosition = a[0]; }
    }
    if (tPosition.nType != 0 || !sub_000000014031A990(pUnit, &tPosition, &nGuid, 1, false))
        return false;
    sub_00000001403923A0(pGame, pUnit, pItem, 1, 2, tPosition.nType, tPosition.nValue, tPosition.nC, *reinterpret_cast<int*>(&tPosition.wX));
    sub_000000014031C6E0(pGame, pUnit, pItem, false);
    if (sub_0000000140275A00(pItem, pUnit))
        sub_000000014031BC80(pGame, pUnit, 0);
    return true;
}

// Makes the item with this code for the player: in the inventory, or on the ground beside him when there is no room and
// bDrop is set. Returns null when it could go nowhere.
// 0x0000000140369690
D2UnitStrc* sub_0000000140369690(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nItemLevel, int nQuality, int bDrop)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    const int nItemId = sub_00000001407D2F30(pDataTables->pItemsLinker, dwCode);
    if (nItemId < 0 || !&pDataTables->pItemsTxt[nItemId])
        return nullptr;
    if (!nItemLevel)
        nItemLevel = sub_000000014032D690(pUnit, 0);
    D2UnitStrc* pItem = sub_000000014032D130(pUnit, nItemId, pGame, 4, nQuality, 0, 0, nItemLevel);
    if (const int nDurability = sub_0000000140256330(pItem))
        sub_0000000140254410(pItem, 72, nDurability, 0);
    if (PlaceItem(pGame, pUnit, pItem))
        return pItem;
    if (bDrop)
    {
        ITEMS_ClearFlag(pItem, 0x4000);
        ITEMS_SetBodyLoc(pItem, 0xFF);
        ITEMS_SetInvPage(pItem, 0);
        UNITS_ChangeAnimMode(pItem, 3);
        sub_000000014027E470(pItem, 0);
        sub_000000014027E4E0(pItem, 0);
        D2CoordStrc tCoord = UNITS_GetCoords(pUnit);
        int nX = tCoord.nX;
        int nY = tCoord.nY;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        const int nSize = !pGame->bExpansion ? 1 : 3;
        nX += 2;
        nY += 3;
        D2CoordStrc tDrop;
        if (sub_000000014029DA80(pRoom, nX, nY))
        {
            tDrop.nX = nX;
            tDrop.nY = nY;
        }
        else
            tDrop = tCoord;
        if (D2ActiveRoomStrc* pDropRoom = FreeCoordinatesImpl(pRoom, &tDrop, &tCoord, nSize, 0x3E01, 0x801, 1, 50, 1))
        {
            sub_0000000140330740(pGame, pUnit, pItem, pDropRoom, tDrop.nX, tDrop.nY);
            return pItem;
        }
    }
    sub_000000014032D2F0(pGame, pItem);
    return nullptr;
}
