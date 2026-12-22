#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestInfoStrc;
struct D2GameStrc
{
    char p00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2ActiveRoomStrc;
struct D2BitBufferStrc { unsigned char* pData; };
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p04[0x1C];
    unsigned char bSpawned;                 // 0x020
    char p21[0xB];
    unsigned int nMonsterId;                // 0x02C
    char p30[0x2E0];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    int nUnk08;                             // 0x08
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct SpawnPoint
{
    D2GameStrc* pGame;                      // 0x00
    void* pUnk08;                           // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x14C];
    D2UnitStrc* pListNext;                  // 0x158
};
int sub_00000001402CA820(D2BitBufferStrc* pBits, int nRow, int nColumn);   // 0x00000001402CA820
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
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

inline D2QuestDataStrc* GetQuest(D2GameStrc* pGame, int nQuestNo)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* p = pGame->pQuestControl->pLastQuest; p; p = p->next)
        if (p->id == nQuestNo)
            return p;
    return nullptr;
}

inline int GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_00000001402CA820(pGame->pQuestControl->pQuestFlags, nQuest, nState);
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

// Spawns the quest's monster at a point, or brings the one it already spawned back, unless the quest is over for the
// whole game or that monster is still there.
// 0x0000000140437150
void sub_0000000140437150(SpawnPoint* pPoint)
{
    D2QuestDataStrc* pQuest = GetQuest(pPoint->pGame, 14);
    if (!pQuest)
        return;
    if (GetGlobalState(pPoint->pGame, 16, 13))
        return;
    D2UnitStrc* pMonster;
    if (pQuest->bSpawned)
    {
        if (FindUnit(pPoint->pGame, 1, pQuest->nMonsterId))
            return;
        pMonster = SpawnMonster(pPoint->pGame, pPoint->pRoom, pPoint->nX, pPoint->nY, 0xFD, 1, -1, pQuest->nMonsterId, 0x20);
    }
    else
        pMonster = SpawnMonster(pPoint->pGame, pPoint->pRoom, pPoint->nX, pPoint->nY, 0xFD, 1, -1, 0, 0);
    if (pMonster)
    {
        pQuest->nMonsterId = pMonster->id;
        pQuest->bSpawned = 1;
    }
}
