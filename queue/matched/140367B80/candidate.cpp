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

struct Quest_140367B80;
struct QuestControl_140367B80 { Quest_140367B80* first; };

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nItemsTxtVersion;                 // +0x106
    char _unk0x107[0x20D1];
    QuestControl_140367B80* control;            // +0x21D8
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

typedef void (*QUESTCALLBACK_140367B80)(Quest_140367B80* pQuest, D2QuestArgStrc* pArg);

struct Quest_140367B80
{
    int id;                                     // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                          // +0x08
    unsigned char nActNo;                       // +0x10
    char _unk0x11[0x25F];
    QUESTCALLBACK_140367B80 pfCallback[15];     // +0x270
    char _unk0x2E8[0x28];
    Quest_140367B80* next;                      // +0x310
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    if (nUnitGUID == -1)
        return nullptr;
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppBucket)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitGUID)
            return pUnit;
    }
    return nullptr;
}

// 0x0000000140367B80
void sub_0000000140367B80(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nNpcGUID, unsigned short nMessage)
{
    D2QuestArgStrc tArg;
    tArg.pGame = pGame;
    tArg.nEventType = 11;
    tArg.pPlayer = pPlayer;
    tArg.nNPCNo = 0;
    D2UnitStrc* pNpc = SUNIT_GetServerUnit(pGame, 1, nNpcGUID);
    tArg.pTarget = pNpc;
    if (pNpc)
        tArg.nNPCNo = pNpc->dwClassId;
    tArg.nMessageIndex = nMessage;
    QuestControl_140367B80* pControl = tArg.pGame->control;
    if (!pControl)
        return;
    Quest_140367B80* pQuestLocal = pControl->first;
    Quest_140367B80*& pQuest = pQuestLocal;
    unsigned char nAct = 0xFF;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom)
        nAct = DATATBLS_GetActFromLevel(tArg.pGame->nItemsTxtVersion, pRoom->roomEx->level->id);
    for (; pQuest; pQuest = pQuest->next)
    {
        QUESTCALLBACK_140367B80 pfCallback = pQuest->pfCallback[tArg.nEventType];
        if (pfCallback && (nAct == 0xFF || nAct == pQuest->nActNo))
            pfCallback(pQuest, &tArg);
    }
}
