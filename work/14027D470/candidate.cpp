#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc { unsigned short wOffsetX; unsigned short wPosX; unsigned short wOffsetY; unsigned short wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int nXPos; int nYPos; };

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x38
    char pad40[0x17D];
    unsigned char tableIndex;               // 0x1BD
};

struct Level
{
    char unk0x00[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x18 - 0x08];
    RoomData* data;                         // 0x18
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1488];
    int nLevelsRecords;                     // 0x1488
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
};

struct LevelPosition_14027D470
{
    int nLevelId;                           // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

__forceinline D2UnitStrc* GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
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
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int GetLevelCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nLevelsRecords;
}

// Fills in an unset position with the client's player position, when the player stands in the named level.
// 0x000000014027D470
void sub_000000014027D470(D2ClientStrc* pClient, LevelPosition_14027D470* pPosition)
{
    if (pPosition->nX != 0 || pPosition->nY != 0)
        return;
    D2_ASSERT(pClient);
    D2UnitStrc* pPlayer = GetPlayer(pClient);
    if (!pPlayer)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    int nLevelId = pRoom->data->level->id;
    if (nLevelId <= 0 || nLevelId >= GetLevelCount(pPlayer->tableIndex))
        return;
    if (nLevelId != pPosition->nLevelId)
        return;
    pPosition->nX = GetX(pPlayer);
    pPosition->nY = GetY(pPlayer);
}
// attempt 2
