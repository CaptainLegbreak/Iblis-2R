#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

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
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
    int dwInteractId;                       // 0x0F8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
    char p168[0x55];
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
struct D2Act2Quest4Strc
{
    char p000[0x10];
    bool bJerhynStartInitialized;           // 0x010
    bool bJerhynPalaceInitialized;          // 0x011
    char p012[0x1];
    bool bJerhynTeleportedToPalace;         // 0x013
    char p014[0x1];
    bool bHaremBlockerInitialized;          // 0x015
    bool abJerhynHaremWalk[2];              // 0x016
    bool bJerhynInPalace;                   // 0x018
    bool bJerhynCoordinatesStored;          // 0x019
    char p01A[0x2];
    bool bGuardAtPost;                      // 0x01C
    bool bGuardSteppedAside;                // 0x01D
    bool bPlayerCloseToHaremBlocker;        // 0x01E
    char p01F[0x1];
    int nPlayerCloseToHaremBlockerGUID;     // 0x020
    D2CoordStrc tHaremBlockerCoords;        // 0x024
    D2CoordStrc tJerhynCoords;              // 0x02C
    char p034[0x8];
    int nHaremBlockerGUID;                  // 0x03C
    int nJerhynGUID;                        // 0x040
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
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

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
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nArg7, int nArg8);   // 0x000000014036AF70
void sub_000000014039F5D0(D2UnitStrc* pUnit, bool bValue);   // 0x000000014039F5D0
int sub_000000014030D150(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014030D150
void sub_000000014030CFD0(D2GameStrc* pGame, UnitCallback pfnCallback, D2UnitStrc* pUnit, void* pArg);   // 0x000000014030CFD0
void sub_00000001403757F0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
struct D2ClientStrc
{
    char p000[0x2A8];
    D2UnitStrc* pPlayer;                    // 0x2A8
};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80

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

inline D2Act2Quest4Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest4Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->pNext)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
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

__forceinline unsigned long long MONSTERAI_CountInteractUnits(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->dwUnitType == 0)
            {
                D2PlayerDataStrc* pData = p->pPlayerData;
                if (pData->pClient && pData->pClient->pPlayer == p)
                {
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->id;
                    if (pData->dwInteractId == nId)
                        ++nCount;
                }
            }
        }
    }
    return nCount;
}

inline bool MONSTERAI_HasInteractUnit(D2UnitStrc* pUnit)
{
    const unsigned long long nCount = MONSTERAI_CountInteractUnits(pUnit);
    sub_000000014039F5D0(pUnit, true);
    return nCount != 0;
}

inline void GAME_RemoveUnit(D2UnitStrc* pUnit, D2GameStrc* pGame)
{
    sub_000000014030CFD0(pGame, sub_000000014030D150, pUnit, nullptr);
    sub_00000001403757F0(pGame, pUnit);
}

inline void QUESTS_GetFreePosition(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom)
{
    // the first and the last two arguments are never read and the link removed them, so their values here are not known
    sub_000000014036AF70(nullptr, pRoom, pCoord, nSize, nMask, ppFreeRoom, 0, 0);
}

inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned int nUnitId, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
    t.p38 = nullptr;
    t.n20 = nUnitId;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(Spawn(&t));
}

inline bool ACT2Q6_IsJerhynTalkDone(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->fState >= 2)
        return true;
    return false;
}

// ACT2Q4_InitializeJerhynMonster (1.14d, body from Iblis-Codex): puts Jerhyn in front of his palace.
// 0x000000014040DE20
void sub_000000014040DE20(D2QuestDataStrc* pQuestData, D2ActiveRoomStrc* pFreeRoom, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord)
{
    D2Act2Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (pQuestDataEx->bJerhynStartInitialized == 1)
    {
        D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nJerhynGUID);
        if (pUnit)
        {
            if (MONSTERAI_HasInteractUnit(pUnit))
                return;
            GAME_RemoveUnit(pUnit, pQuestData->pGame);
            pQuestDataEx->bJerhynStartInitialized = false;
        }
    }
    if (pQuestDataEx->bJerhynPalaceInitialized == 1)
        return;
    const int nX = pCoord->nX;
    pCoord->nX = ACT2Q6_IsJerhynTalkDone(pQuestData->pGame) ? nX + 15 : nX - 10;
    pCoord->nY -= 3;
    pFreeRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, pCoord->nX, pCoord->nY);
    QUESTS_GetFreePosition(pRoom, pCoord, 3, 0x100, &pFreeRoom);
    D2ActiveRoomStrc* pSpawnRoom = pFreeRoom;
    D2UnitStrc* pNpc = SpawnMonster(pQuestData->pGame, pSpawnRoom, pCoord->nX, pCoord->nY, 201, 1, -1, 0, 0);
    if (!pNpc)
        pNpc = SpawnMonster(pQuestData->pGame, pSpawnRoom, pCoord->nX, pCoord->nY, 201, 1, 2, 0, 0);
    if (pNpc)
    {
        pNpc->dwFlagEx |= 0x3000000;
        pQuestDataEx->bJerhynPalaceInitialized = true;
        if (!pQuestDataEx->bJerhynCoordinatesStored)
        {
            pQuestDataEx->bJerhynCoordinatesStored = true;
            pQuestDataEx->tJerhynCoords.nX = pCoord->nX;
            pQuestDataEx->tJerhynCoords.nY = pCoord->nY;
        }
    }
}
