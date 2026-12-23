// argument 5 of sub_000000014036BC40 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct MapAi
{
    int nNodes;                             // 0x00
    void* pPosition;                        // 0x08
};
struct AiControl
{
    char p00[0x78];
    MapAi* pMapAi;                          // 0x78
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    AiControl* pAiControl;                  // 0x38
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    char p00[0x10];
    D2CoordStrc tPos;                       // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                                 // 0x008
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char p000[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
D2UnitStrc* sub_000000014036BC40(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuest, short nMonster);   // 0x000000014036BC40
struct State_1403893F0;
bool sub_00000001403893F0(State_1403893F0* pState);   // 0x00000001403893F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
// iblis: differs its first argument is the room that UNITS_GetRoom gives back
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400

struct Quest_14038BC50
{
    char p000[0xAC];
    int nObjectState;                       // 0x0AC
    bool bSpawned;                          // 0x0B0
    char p0B1[7];
    int nMonsterId;                         // 0x0B8
    char p0BC[0x54];
    int nX;                                 // 0x110
    int nY;                                 // 0x114
    char p118[4];
    int nObjectId;                          // 0x11C
    bool bWaiting;                          // 0x120
    char p121[7];
    MapAi* pMapAi;                          // 0x128
    char p130[8];
    bool bMapAiMoved;                       // 0x138
};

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


inline AiControl* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->pAiControl;
}

inline MapAi** GetMapAi(D2UnitStrc* pUnit)
{
    return &GetAiControl(pUnit)->pMapAi;
}

inline void MoveMapAi(MapAi** ppFrom, MapAi** ppTo)
{
    *ppTo = *ppFrom;
    *ppFrom = nullptr;
}

inline void RemoveUnit(D2UnitStrc* pUnit)
{
    const int nId = pUnit->id;
    const int nType = pUnit->dwUnitType;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    sub_000000014023CB20(pRoom, nType, nId);
    sub_00000001402AA400(pUnit);
}

// Act 5 quest: opens the object that holds the quest's monster in two steps, then puts the monster in its place and
// hands it its route. Says whether the monster has been made.
// 0x000000014038BC50
bool sub_000000014038BC50(D2GameStrc* pGame, Quest_14038BC50* pQuest)
{
    if (pQuest->bSpawned)
        return false;
    D2UnitStrc* pObject = FindUnit(pGame, 2, pQuest->nObjectId);
    if (pQuest->nObjectState == 0)
    {
        if (pObject)
            UNITS_ChangeAnimMode(pObject, 2);
        pQuest->nObjectState = 1;
        return false;
    }
    if (pQuest->nObjectState != 1)
        return false;
    pQuest->nObjectState = 2;
    if (!pObject)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pObject);
    const int nX = pQuest->nX;
    const int nY = pQuest->nY;
    D2UnitStrc* pMonster = sub_000000014036BC40(pGame, nX, nY, pRoom, 0, 0x20F);
    if (!pMonster)
        return false;
    RemoveUnit(pObject);
    MapAi** ppMapAi = GetMapAi(pMonster);
    if (pQuest->pMapAi && pQuest->pMapAi->pPosition && !pQuest->bMapAiMoved)
    {
        MoveMapAi(&pQuest->pMapAi, ppMapAi);
        pQuest->bMapAiMoved = true;
    }
    pQuest->nMonsterId = pMonster->id;
    pQuest->bSpawned = true;
    sub_00000001403893F0(reinterpret_cast<State_1403893F0*>(pQuest));
    pQuest->bWaiting = false;
    return true;
}
