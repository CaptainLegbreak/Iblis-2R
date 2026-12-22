// Quest event 11 for a player and an NPC (by GUID, -1 for none): fills the quest argument with the NPC and its class,
// then runs each quest's event-11 callback, limited to the act the player stands in when the player has a room.
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                             // +0x00
    unsigned int dwClassId;                     // +0x04
    int id;                               // +0x08
    char _unk0x0C[0x14C];
    D2UnitStrc* pListNext;                      // +0x158
};
struct Level_14036BB80 { char pad00[0x1f8]; int id; };
struct RoomEx_14036BB80 { char pad00[0x90]; Level_14036BB80* level; };
struct D2ActiveRoomStrc { char pad00[0x18]; RoomEx_14036BB80* roomEx; };

struct Quest_1403667B0;
struct QuestControl_1403667B0 { Quest_1403667B0* first; };

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nItemsTxtVersion;                 // +0x106
    char _unk0x107[0x20D1];
    QuestControl_1403667B0* control;            // +0x21D8
    char _unk0x21E0[0x50];
    D2UnitStrc* pPlayerList[128];               // +0x2230
    D2UnitStrc* pMonsterList[128];              // +0x2630
    D2UnitStrc* pObjectList[128];               // +0x2A30
    D2UnitStrc* pItemList[128];                 // +0x2E30
    D2UnitStrc* pMissileList[128];              // +0x3230
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                          // +0x00
    int nEventType;                             // +0x08
    D2UnitStrc* pTarget;                        // +0x10
    D2UnitStrc* pPlayer;                        // +0x18
    void* _unk0x20;                             // +0x20
    unsigned long long nNPCNo;                  // +0x28
    unsigned short nMessageIndex;               // +0x30
};

typedef void (*QUESTCALLBACK_1403667B0)(Quest_1403667B0* pQuest, D2QuestArgStrc* pArg);

struct Quest_1403667B0
{
    int id;                                     // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                          // +0x08
    unsigned char nActNo;                       // +0x10
    char _unk0x11[0x25F];
    QUESTCALLBACK_1403667B0 pfCallback[15];     // +0x270
    char _unk0x2E8[0x28];
    Quest_1403667B0* next;                      // +0x310
};

static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0

// 0x00000001403667B0
void sub_00000001403667B0(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, void* pExtra)
{
    D2_ASSERT(pUnit);
    D2QuestArgStrc tArg;
    tArg.pGame = *(D2GameStrc**)((char*)pUnit + 0x2E0);
    tArg.nEventType = 0;
    tArg.pTarget = pTarget;
    tArg.pPlayer = pPlayer;
    tArg.nNPCNo = (unsigned long long)pExtra;
    QuestControl_1403667B0* pControl = tArg.pGame->control;
    if (!pControl)
        return;
    Quest_1403667B0* pQuestLocal = pControl->first;
    Quest_1403667B0*& pQuest = pQuestLocal;
    unsigned char nAct = 0xFF;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom)
        nAct = DATATBLS_GetActFromLevel(tArg.pGame->nItemsTxtVersion, pRoom->roomEx->level->id);
    for (; pQuest; pQuest = pQuest->next)
    {
        QUESTCALLBACK_1403667B0 pfCallback = pQuest->pfCallback[tArg.nEventType];
        if (pfCallback && (nAct == 0xFF || nAct == pQuest->nActNo))
            pfCallback(pQuest, &tArg);
    }
}
