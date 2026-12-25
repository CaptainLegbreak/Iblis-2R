#include "D2Assert.h"

struct D2PlayerDataStrc;
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2ObjectsTxt
{
    char unk0x000[0x90];
    int nSizeX;                             // 0x090
    char unk0x094[0x168 - 0x94];
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
    char unk0x29C[0x1528 - 0x29C];
    D2ObjectsTxt* pObjectsTxt;              // 0x1528
    unsigned long long nObjectsTxtRecordCount; // 0x1530
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct D2InventoryStrc;
struct D2ClientStrc
{
    char unk0x000[0x26C];
    int nUnitType;                         // 0x26C
    int nUnitId;                         // 0x270
    char unk0x274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char unk0x2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2PresetUnitStrc
{
    int nMode;                              // 0x00
    int nIndex;                             // 0x04
    int nXpos;                              // 0x08
    char unk0x0C[4];
    D2PresetUnitStrc* pNext;                // 0x10
    char unk0x18[8];
    int nUnitType;                          // 0x20
    int nYpos;                              // 0x24
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x74 - 0x54];
    int nRoomType;                        // 0x74
    char unk0x78[0x98 - 0x78];
    D2PresetUnitStrc* pPresetUnits;         // 0x98
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x18 - 0x08];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x40 - 0x20];
    int nNumRooms;                          // 0x40
    char unk0x44[0x80 - 0x44];
    int nSubtileX;                          // 0x80
    int nSubtileY;                          // 0x84
};


D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom);   // 0x00000001402B3C30
void DRLGPRESET_SpawnHardcodedPresetUnits(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom);   // 0x00000001402A18F0
void DRLGACTIVATE_CreateRoom(unsigned char v, D2DrlgRoomStrc* r);   // 0x000000014027FA30
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140281670(D2UnitStrc* u, int x, int y, int targetSize);   // 0x0000000140281670

struct Storage
{
    D2UnitStrc* pUnit;                      // 0x00
    D2InventoryStrc* pInventory;            // 0x08
    D2GameStrc* pGame;                      // 0x10
};

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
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
    if (nState < 0 || nState >= DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return (pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31))) != 0;
    return 0;
}

inline D2ClientStrc* CLIENTS_GetFromPlayer(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit))
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, int bAny)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bAny)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = pPlayer;
    return pPlayer;
}

inline void DUNGEON_GetAdjacentRooms(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, unsigned int* pNumRooms)
{
    D2_ASSERT(pRoom);
    *pNumRooms = pRoom->nNumRooms;
    *pppRoomList = pRoom->ppRoomList;
}

inline void DRLG_StreamRoom(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom)
{
    if (!(pDrlgRoom->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(nVersion, pDrlgRoom);
    if (!(pDrlgRoom->dwFlags & 0x2000000) && pDrlgRoom->nRoomType == 2)
        DRLGPRESET_SpawnHardcodedPresetUnits(nVersion, pDrlgRoom);
    if (!(pDrlgRoom->dwFlags & 0x100000))
        DRLGACTIVATE_CreateRoom(nVersion, pDrlgRoom);
}

inline int DATATBLS_GetObjectsTxtRecordCount(unsigned char nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nObjectsTxtRecordCount;
}

inline D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nVersion, int nObjectId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    D2_ASSERT((unsigned long long)nObjectId < pDataTables->nObjectsTxtRecordCount);
    return &pDataTables->pObjectsTxt[nObjectId];
}

// Whether a place is within a distance of the unit. The distance comes in as an argument, but the link put in 0x32, the
// one value it saw.
inline bool UNITS_IsNear(D2UnitStrc* pUnit, int nX, int nY, int nSize, unsigned int nDistance)
{
    return (unsigned int)sub_0000000140281670(pUnit, nX, nY, nSize) <= 0x32;
}

inline bool PRESET_IsObject(D2PresetUnitStrc* pPresetUnit, int nObjectId)
{
    return pPresetUnit->nUnitType == 2 && pPresetUnit->nIndex == 0x10B;
}

// Whether the player stands near a preset object of the kind; the one caller asks for the stash (object 0x10B) within
// 0x32, and the link put both numbers into the code.
// 0x00000001402D7880
bool sub_00000001402D7880(Storage* pThis, int nObjectId, unsigned int nDistance)
{
    const unsigned int nMaxDistance = nDistance;

    D2ActiveRoomStrc** ppRoomList = nullptr;
    D2ActiveRoomStrc**& ppRooms = ppRoomList;
    unsigned int nRooms = 0;
    if (UNITS_GetUnitType(pThis->pUnit) != 0 || STATES_CheckState(pThis->pUnit, 7))
        return false;
    D2ClientStrc* pClient = CLIENTS_GetFromPlayer(pThis->pUnit);
    if (!CLIENTS_GetPlayer(pClient, 0) || !UNITS_GetRoom(CLIENTS_GetPlayer(pClient, 0)))
        return false;
    DUNGEON_GetAdjacentRooms(UNITS_GetRoom(CLIENTS_GetPlayer(pClient, 0)), &ppRooms, &nRooms);
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        DRLG_StreamRoom(pThis->pGame->nItemFormat, ppRooms[i]->data);
        for (D2PresetUnitStrc* pPresetUnit = ppRooms[i]->data->pPresetUnits; pPresetUnit; pPresetUnit = pPresetUnit->pNext)
        {
            if (pPresetUnit->nUnitType == 2 && pPresetUnit->nIndex == 0x10B && pPresetUnit->nIndex >= 0
                && pPresetUnit->nIndex < DATATBLS_GetObjectsTxtRecordCount(pThis->pGame->nItemFormat))
            {
                const int nX = ppRooms[i]->nSubtileX + pPresetUnit->nXpos;
                const int nY = ppRooms[i]->nSubtileY + pPresetUnit->nYpos;
                const int nSize = DATATBLS_GetObjectsTxtRecord(pThis->pGame->nItemFormat, pPresetUnit->nIndex)->nSizeX;
                if (UNITS_IsNear(CLIENTS_GetPlayer(pClient, 0), nX, nY, nSize, nMaxDistance))
                    return true;
            }
        }
    }
    return false;
}

