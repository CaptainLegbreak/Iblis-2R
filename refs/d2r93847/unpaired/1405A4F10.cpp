// 0x00000001405A4F10  Source/D2Game/Quests/a2q4.cpp
// Adapted from Iblis-Codex's ACT2Q4_UnitIterate_SetPrimaryGoalDoneForPartyMembers (1.14d, Source/D2Game/Quests/a2q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void ACT2Q4_UnitIterate_SetPrimaryGoalDone(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405A1940

// 0x00000001405A4F10
int ACT2Q4_UnitIterate_SetPrimaryGoalDoneForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1) == 1)
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_GetLevelIdFromRoom(pRoom) != 74)
    {
        return 0;
    }

    QUESTRECORD_SetQuestState(pQuestFlags, 12, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 0);
    QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, 12);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 8);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 7);

    const unsigned short nPartyId = SUNIT_GetPartyId(pUnit);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, ACT2Q4_UnitIterate_SetPrimaryGoalDone, nullptr);
    }

    return 0;
}
