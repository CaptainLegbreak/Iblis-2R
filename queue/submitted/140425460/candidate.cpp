#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2ActiveRoomStrc;
struct D2StaticPathStrc
{
    char p00[0x10];
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short nSubX;                   // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nSubY;                   // 0x04
    unsigned short nY;                      // 0x06
};
struct QuestPortal
{
    char p00[0x60];
    unsigned int nObjectId;                 // 0x60
    unsigned char bPending;                 // 0x64
    unsigned char bSpawned;                 // 0x65
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x2C];
    union { void* pPath; D2StaticPathStrc* pStatic; D2DynamicPathStrc* pDynamic; };   // 0x038
    char p40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001403B4430(D2GameStrc* pGame, D2UnitStrc* pSource, D2ActiveRoomStrc* pRoom, int nX, int nY, int nLevelId, D2UnitStrc** ppObject, int nObjectId, int nArg9, int nArg10);   // 0x00000001403B4430
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStatic->nTileX;
    default:
        if (pUnit->pDynamic) return pUnit->pDynamic->nX;
        return 0;
    }
}

inline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStatic->nTileY;
    default:
        if (pUnit->pDynamic) return pUnit->pDynamic->nY;
        return 0;
    }
}

inline int Spawn(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY) 
{
    return sub_00000001403B4430(pGame, nullptr, pRoom, nX, nY, 38, nullptr, 60, 1, 0);
}

// Opens the quest's portal beside its object, once the object exists.
// 0x0000000140425460
bool sub_0000000140425460(D2GameStrc* pGame, QuestPortal* pQuest)
{
    D2UnitStrc* pObject = FindUnit(pGame, 2, pQuest->nObjectId);
    if (!pObject)
    {
        pQuest->bPending = 0;
        return true;
    }
    const int nY = GetY(pObject) + 4;
    if (Spawn(pGame, UNITS_GetRoom(pObject), GetX(pObject) + 4, nY))
    {
        pQuest->bPending = 0;
        pQuest->bSpawned = 1;
        return true;
    }
    return false;
}
