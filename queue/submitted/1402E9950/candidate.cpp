#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;
struct D2PlayerDataStrc
{
    char p00[0x78];
    int nLevelFlags;                        // 0x78
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x1A5];
    unsigned char nDataSet;                 // 0x1BD
};
struct Level
{
    char p000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char p00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char p08[0x10];
    RoomData* data;                         // 0x18
    char p20[0x20];
    int nNumRooms;                          // 0x40
};
struct D2MonRegDataStrc
{
    char p000[0x2E8];
    bool bDesecrated;                       // 0x2E8
};
struct DesecratedLevel
{
    int nLevelId;                           // 0x00
    char p04[0xC];

    bool operator==(int nId) const { return nLevelId == nId; }
};
struct D2GameStrc
{
    char p0000[0x1D0];
    D2MonRegDataStrc* pMonReg[0xACA];       // 0x1D0
    DesecratedLevel* pLevels;               // 0x5820
    unsigned long long nLevels;             // 0x5828
};
struct D2ClientStrc
{
    char p000[0x26C];
    int nUnitType;                         // 0x26C
    int nUnitId;                           // 0x270
    char p274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char p280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char p2B8[8];
    D2ActiveRoomStrc* pRoom;                // 0x2C0
    char p2C8[0x218];
    unsigned int dwFlags;                   // 0x4E0
    char p4E4[0x494];
    int bInDesecratedLevel;                 // 0x978
};
struct D2DataTablesStrc
{
    char p0000[0x18A8];
    int* pLevelList;                        // 0x18A8
    int nLevelList;                         // 0x18B0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

void sub_00000001402E8D30(D2ClientStrc* pClient, D2ActiveRoomStrc* pNew, D2ActiveRoomStrc* pOld);   // 0x00000001402E8D30
void LEVEL_AddClient(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x00000001402ECF60
void sub_00000001402ED220(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x00000001402ED220
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void PLRMODE_SendPlayerUpdates(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient, int nUnused);   // 0x0000000140339310

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    (nVersion >= 1 && nVersion <= 3) || (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0);
    return g_aDataTables[nVersion].pDataTables;
}
inline int* DATATBLS_GetLevelList(unsigned char nVersion, int* pCount)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    *pCount = pTables->nLevelList;
    return pTables->pLevelList;
}
inline int DUNGEON_GetLevelFlag(unsigned char nVersion, int nLevelId)
{
    int nCount;
    int* pList = DATATBLS_GetLevelList(nVersion, &nCount);
    for (int i = 0; i < nCount; ++i)
    {
        if (nLevelId == *pList)
            return 1 << i;
        ++pList;
    }
    return 0;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->level->id;
}
inline bool HasRoom(D2ActiveRoomStrc** ppRooms, int nRooms, D2ActiveRoomStrc* pRoom)
{
    int j = 0;
    if (nRooms > 0)
    {
        D2ActiveRoomStrc** pp = ppRooms;
        do
        {
            if (pRoom == *pp)
                return true;
            ++j;
            ++pp;
        } while (j < nRooms);
    }
    return false;
}
inline void DUNGEON_GetAdjacentRooms(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRooms, int* pCount)
{
    
    *pCount = pRoom->nNumRooms;
    *pppRooms = pRoom->ppRoomList;
}
inline unsigned char UNITS_GetGameVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}
inline int UNITS_GetLevelFlags(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->nLevelFlags;
}
inline void UNITS_SetLevelFlags(D2UnitStrc* pUnit, int nFlags)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    pUnit->pPlayerData->nLevelFlags = nFlags;
}
inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, int bCached)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bCached)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pUnit = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pUnit)
        pClient->pPlayer = pUnit;
    return pUnit;
}
inline bool ANY_Of(DesecratedLevel* pFirst, DesecratedLevel* pLast, int nLevelId)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nLevelId == nLevelId)
            return true;
    }
    return false;
}
inline bool GAME_IsLevelDesecrated(D2GameStrc* pGame, int nLevelId)
{
    D2MonRegDataStrc* pRegion = pGame->pMonReg[nLevelId];
    if (!pRegion)
        return false;
    bool bInArray = ANY_Of(pGame->pLevels, pGame->pLevels + pGame->nLevels, nLevelId);
    bool bRegion = pRegion->bDesecrated;
    if (bInArray != bRegion)
        return false;
    return bInArray;
}
inline void CLIENTS_UpdateLevelFlags(D2ClientStrc* pClient)
{
    if (!pClient->pRoom)
        return;
    if (!pClient->pPlayer)
        return;
    int nLevelId = DUNGEON_GetLevelIdFromRoom(pClient->pRoom);
    int nFlags = UNITS_GetLevelFlags(pClient->pPlayer);
    nFlags |= DUNGEON_GetLevelFlag(UNITS_GetGameVersion(pClient->pPlayer), nLevelId);
    UNITS_SetLevelFlags(pClient->pPlayer, nFlags);
}

// A client's player goes to another room: rooms that come into reach get the client, the others lose it.
// 0x00000001402E9950
void sub_00000001402E9950(D2ClientStrc* pClient, D2ActiveRoomStrc* pNew)
{
    if (!pClient || !pClient->pGame)
        return;
    D2ActiveRoomStrc* pOld = pClient->pRoom;
    if (pOld == pNew)
        return;
    sub_00000001402E8D30(pClient, pNew, pOld);

    D2ActiveRoomStrc** ppNew = nullptr;
    int nNew = 0;
    if (pNew)
        DUNGEON_GetAdjacentRooms(pNew, &ppNew, &nNew);
    D2ActiveRoomStrc** ppOld = nullptr;
    int nOld = 0;
    if (pOld)
        DUNGEON_GetAdjacentRooms(pOld, &ppOld, &nOld);

    if (nNew > 0)
    {
        D2ActiveRoomStrc** ppRoom = ppNew;
        for (int i = 0; i < nNew; ++i, ++ppRoom)
        {
            if (!HasRoom(ppOld, nOld, *ppRoom))
            {
                LEVEL_AddClient(pClient->pGame, *ppRoom, pClient);
            }
        }
    }
    {
        D2ActiveRoomStrc** ppRoom = ppOld;
        for (int i = 0; i < nOld; ++i, ++ppRoom)
        {
            if (!HasRoom(ppNew, nNew, *ppRoom))
            {
                sub_00000001402ED220(pClient->pGame, *ppRoom, pClient);
                if (pClient->pRoom == *ppRoom)
                {
                    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, 0);
                    PLRMODE_SendPlayerUpdates(pClient->pGame, pPlayer, pClient, 0);
                }
            }
        }
    }

    pClient->pRoom = pNew;
    int nLevelId = DUNGEON_GetLevelIdFromRoom(pClient->pRoom);
    D2GameStrc* pGame = pClient->pGame;
    if (GAME_IsLevelDesecrated(pGame, nLevelId))
        pClient->bInDesecratedLevel = 1;
    CLIENTS_UpdateLevelFlags(pClient);
}
