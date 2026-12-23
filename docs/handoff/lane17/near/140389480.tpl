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
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void* sub_00000001403767C0(int nUnitType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nFlags, int nArg8, int nArg9, void* pArg10);   // 0x00000001403767C0

struct QuestInfo_140389480
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                      // 0x08
};
struct Quest_140389480
{
    char p000[0x91];
    bool bSpawned;                          // 0x091
    char p092[2];
    int nMonsterId;                         // 0x094
    char p098[0x1A];
    bool bPortal;                           // 0x0B2
    char p0B3;
    int nPortalId;                          // 0x0B4
    char p0B8[0x29];
    bool bObject;                           // 0x0E1
    char p0E2[2];
    int nObjectId;                          // 0x0E4
    char p0E8[0x20];
    MapAi* pMapAi;                          // 0x108
    char p110[8];
    bool bMapAiMoved;                       // 0x118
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
    if (!pUnit |\
| pUnit->dwUnitType != 1)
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

inline int GetX(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tPos.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int GetY(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tPos.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline void GetPosition(D2UnitStrc* pUnit, D2CoordStrc* pPos)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pPos);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pPos = pUnit->pStaticPath->tPos;
        return;
    }
    if (pUnit->pDynamicPath)
    {
        pPos->nX = pUnit->pDynamicPath->nX;
        pPos->nY = pUnit->pDynamicPath->nY;
    }
    else
    {
        pPos->nX = 0;
        pPos->nY = 0;
    }
}

// Act 5 quest: puts the quest's monster at the object that marks its place in town and hands it its route, then opens
// a portal (object 189) where it stands.
// 0x0000000140389480
void sub_0000000140389480(QuestInfo_140389480* pInfo, Quest_140389480* pQuest)
{
    if ({{pQuest->bObject != 1||!pQuest->bObject}})
        return;
    D2UnitStrc* pObject = FindUnit(pInfo->pGame, 2, pQuest->nObjectId);
    if (!pObject)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pObject);
    const int nX = GetX(pObject);
    const int nY = GetY(pObject);
    if (pQuest->bSpawned)
        return;
    D2UnitStrc* pMonster = sub_000000014036BC40(pInfo->pGame, nX, nY, pRoom, {{1||nX||2||pQuest->bSpawned||nY||0}}, 0x200);
    if (!pMonster)
        return;
    pQuest->nMonsterId = pMonster->id;
    pQuest->bSpawned = true;
    MapAi** ppMapAi = GetMapAi(pMonster);
    if (pQuest->pMapAi && pQuest->pMapAi->pPosition && !pQuest->bMapAiMoved)
    {
        {{pQuest->bMapAiMoved = true;
        MoveMapAi(&pQuest->pMapAi, ppMapAi);||MoveMapAi(&pQuest->pMapAi, ppMapAi);
        pQuest->bMapAiMoved = true;}}
    }
    D2CoordStrc tPos;
    GetPosition(pMonster, &tPos);
    D2ActiveRoomStrc* pPortalRoom = sub_000000014029DA80(UNITS_GetRoom(pMonster), tPos.nX, tPos.nY);
    if (pPortalRoom)
    {
        D2UnitStrc* pPortal = static_cast<D2UnitStrc*>(sub_00000001403767C0(2, 189, tPos.nX, tPos.nY, pInfo->pGame, pPortalRoom, 1, 1, 0, nullptr));
        if (pPortal)
        {
            pQuest->bPortal = true;
            pQuest->nPortalId = pPortal->id;
        }
    }
    sub_00000001403893F0(reinterpret_cast<State_1403893F0*>(pInfo));
}
