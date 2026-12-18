// 0x00000001405DA980  Source/D2Game/Quests/a1q4.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex OBJECTS_OperateFunction10_CainGibbet (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO (MIT):
// Cain's gibbet in Tristram: opens the cage, schedules his release and credits the rescuer's party.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2ActiveRoomStrc;
struct D2ItemDropStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x3C];
    int nPlayerGUID;                                 // +0x3C
    char _unk0x40[0x10];
    unsigned char bCompleted;                        // +0x50
    char _unk0x51[0x3];
    int nCainGibbetObjectMode;                       // +0x54
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x78[0x290];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bSet);   // 0x00000001402F0530
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void sub_00000001405DD1A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405DD1A0

// 0x00000001405DA980
int OBJECTS_OperateFunction10_CainGibbet(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 4);
    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestData->bNotIntro || pQuestDataEx->bCompleted || pQuestData->fState >= 6)
    {
        return 0;
    }

    D2UnitStrc* pPlayer = pOp->hPlayer;
    D2GameStrc* pGame = pOp->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 4, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 4, 0))
    {
        SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }

    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8) + pOp->pGame->dwGameFrame, 0, 0, 0);
    pQuestDataEx->nCainGibbetObjectMode = 3;
    pQuestDataEx->nPlayerGUID = UNITS_GetUnitId(pOp->hPlayer, "D2Game\\src\\Quests\\a1q4.cpp", 1463);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 7, pOp->pGame->dwGameFrame + 17, 0, 0, 0);
    DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pOp->hObject), 0);
    QUESTRECORD_SetQuestState(pQuestFlags, 4, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 4, 1);
    QUESTS_UpdatePlayerFlags(pOp->pGame, pOp->hPlayer);
    const unsigned short nPartyId = SUNIT_GetPartyId(pOp->hPlayer);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pOp->pGame, nPartyId, sub_00000001405DD1A0, nullptr);
    }

#line 1474 "D2Game\\src\\Quests\\a1q4.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
