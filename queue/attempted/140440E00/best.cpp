// Iblis-Codex: ACT3Q7_SpawnVileDogs (Source/D2Game/Quests/a3q7.cpp).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Path
{
    unsigned short nOffsetX;                // 0x00
    unsigned short x;                       // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                       // 0x06
    char aPad08[8];
    D2CoordStrc tStatic;                    // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    int dwUnitId;                           // 0x008
    char aPad00C[0x2C];
    Path* pPath;                            // 0x038
    char aPad040[0x118];
    D2UnitStrc* nextBucket;                 // 0x158
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct QuestControl
{
    char aPad00[0x24];
    D2SeedStrc tSeed;                       // 0x24
};
struct D2GameStrc
{
    char aPad0000[0x21D8];
    QuestControl* pQuestControl;            // 0x21D8
};
struct D2QuestDataStrc
{
    char aPad00[0x2C];
    bool bVileDogsSpawned;                  // 0x2C
    bool bVileDogSpawnTimerCreated;         // 0x2D
    char aPad2E[2];
    int nUnitGUID;                          // 0x30
};
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
extern const D2CoordStrc g_00000001419F9570[8];   // 0x00000001419F9570

int sub_0000000140440C00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140440C00
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nUnused1, int nUnused2);   // 0x000000014036AF70
void* sub_00000001403767C0(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x00000001403767C0

struct D2GameUnits
{
    char aPad0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
// The body verified for 0x0000000140377260, here because the caller was compiled knowing which registers it leaves alone (LTCG).
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGameArg, unsigned int nUnitGUID)
{
    D2GameUnits* const pGame = reinterpret_cast<D2GameUnits*>(pGameArg);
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

__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nType, int nId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** const pList = sub_0000000140377260(nType, pGame, static_cast<unsigned int>(nId));
    if (pList)
    {
        for (D2UnitStrc* pUnit = *pList; pUnit; pUnit = pUnit->nextBucket)
        {
            if (pUnit->dwUnitId == nId)
                return pUnit;
        }
    }
    return nullptr;
}
__forceinline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->tSeed;
}
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nNext);
    pSeed->nHighSeed = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext);
}
__forceinline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoords = pUnit->pPath->tStatic;
        break;
    default:
        if (pUnit->pPath)
        {
            pCoords->nX = pUnit->pPath->x;
            pCoords->nY = pUnit->pPath->y;
        }
        else
        {
            pCoords->nX = 0;
            pCoords->nY = 0;
        }
        break;
    }
}

// Spawns the vile dogs around the quest's monster, once.
// 0x0000000140440E00
bool sub_0000000140440E00(D2GameStrc* pGame, D2QuestDataStrc* pQuest)
{
    if (!pQuest->bVileDogsSpawned)
    {
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_0000000140440C00);
        pQuest->bVileDogsSpawned = true;
        pQuest->bVileDogSpawnTimerCreated = false;
        D2UnitStrc* const pUnit = SUNIT_GetServerUnit(pGame, 1, pQuest->nUnitGUID);
        if (pUnit)
        {
            const unsigned int nRand = SEED_RollRandomNumber(QUESTS_GetGlobalSeed(pGame)) & 1;
            D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pUnit);
            D2CoordStrc tCoords;
            UNITS_GetCoords(pUnit, &tCoords);
            for (unsigned int i = nRand; i < 8; ++i)
            {
                D2CoordStrc tPos = tCoords;
                tPos.nY += g_00000001419F9570[i].nY;
                tPos.nX += g_00000001419F9570[i].nX;
                D2ActiveRoomStrc* pFoundRoom;
                sub_000000014036AF70(pGame, pRoom, &tPos, 3, 0x3F11, &pFoundRoom, 0, 0);
                if (pFoundRoom)
                    sub_00000001403767C0(2, 0x83, tPos.nX, tPos.nY, pGame, pFoundRoom, 1, 0, 0, nullptr);
            }
        }
    }
    return true;
}
