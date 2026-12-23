#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2MissileDataStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    union { D2PlayerDataStrc* pPlayerData; D2MissileDataStrc* pMissileData; };          // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
    char p054[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x000
    char p008[0x10];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x018
    char p020[0x20];
    int nNumRooms;                          // 0x040
    char p044[0x64];
    D2UnitStrc* pUnitFirst;                 // 0x0A8
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    union { D2CoordStrc tCoord; struct { int nX; int nY; }; };// 0x010
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    unsigned char nTargetY;                 // 0x034
};
struct D2Act1Quest5Strc
{
    char p000[0x68];
    int nObjectGUIDs[8];                    // 0x068
    unsigned short nCountessChestCount;     // 0x088
    char p08A[0x86];
    D2CoordStrc tCoord;                     // 0x110
    bool bCountessKilled;                   // 0x118
    bool bDeathMissilesCreated;             // 0x119
};
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2UnitStrc* sub_00000001403AF9F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel, int nArg5, int nMissile, int nX, int nY);   // 0x00000001403AF9F0

struct UnitLists_140377260
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_140377260* pLists = reinterpret_cast<UnitLists_140377260*>(pGame);
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset)
{
    if (!pRoom)
        return;
    if (bReset)
        pRoom->pDrlgRoom->dwFlags &= ~0x400000;
    else
        pRoom->pDrlgRoom->dwFlags |= 0x400000;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (D2DynamicPathStrc* pPath = pUnit->pDynamicPath)
        {
            pCoord->nY = pPath->wPosY;
            pCoord->nX = pPath->wPosX;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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

inline int* MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nTargetX;
    return nullptr;
}

inline void MISSILE_SetTargetX(D2UnitStrc* pUnit, int nTargetX)
{
    if (int* pTarget = MISSILE_GetTargetX(pUnit))
        *pTarget = nTargetX;
}

inline unsigned char* MISSILE_GetTargetY(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nTargetY;
    return nullptr;
}

inline void MISSILE_SetTargetY(D2UnitStrc* pUnit, unsigned char nTargetY)
{
    if (unsigned char* pTarget = MISSILE_GetTargetY(pUnit))
        *pTarget = nTargetY;
}

inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned int nUnitId, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
    t.n20 = nUnitId;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.p38 = nullptr;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(Spawn(&t));
}

// ACT1Q5_SpawnTowerChestMissiles (1.14d, body from Iblis-Codex): lets the countess's fire bolts open the tower chests.
// 0x00000001404295F0
void sub_00000001404295F0(D2QuestDataStrc* pQuestData, D2Act1Quest5Strc* pQuestDataEx)
{
    if (!pQuestDataEx->bCountessKilled || pQuestDataEx->bDeathMissilesCreated)
        return;
    D2UnitStrc* pTrapFirebolt = nullptr;
    for (int i = 0; i < pQuestDataEx->nCountessChestCount; ++i)
    {
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nObjectGUIDs[i]);
        if (!pObject)
            continue;
        D2CoordStrc tCoord = pQuestDataEx->tCoord;
        if (!pTrapFirebolt)
        {
            D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pObject), tCoord.nX, tCoord.nY);
            if (pRoom)
                pTrapFirebolt = SpawnMonster(pQuestData->pGame, pRoom, tCoord.nX, tCoord.nY, 326, 12, -1, 0, 8);
            if (!pTrapFirebolt)
            {
                UNITS_GetCoords(pObject, &tCoord);
                tCoord.nX += 5;
                tCoord.nY += 5;
                pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pObject), tCoord.nX, tCoord.nY);
                pTrapFirebolt = SpawnMonster(pQuestData->pGame, pRoom, tCoord.nX, tCoord.nY, 326, 12, -1, 0, 8);
            }
        }
        if (pTrapFirebolt)
        {
            pQuestDataEx->bDeathMissilesCreated = true;
            D2UnitStrc* pMissile = sub_00000001403AF9F0(pQuestData->pGame, pTrapFirebolt, 0, 1, -1, 332, CLIENTS_GetUnitX(pObject), CLIENTS_GetUnitY(pObject));
            if (pMissile)
            {
                MISSILE_SetTargetX(pMissile, pQuestDataEx->nObjectGUIDs[i]);
                MISSILE_SetTargetY(pMissile, 0);
                DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pMissile), 0);
            }
        }
    }
}
