// 0x00000001405F0B30  Source/D2Game/Quests/a3q5.cpp
// Adapted from Iblis-Codex's ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill (1.14d).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;                      // +0x00
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act3Quest5Strc tQuestDataEx;                   // +0x20
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0

// 0x00000001405F0B30
int ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    D2ActiveRoomStrc* pPlayerRoom = UNITS_GetRoom(pUnit);
    if (!pPlayerRoom)
    {
        return 0;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 21, 4))
    {
        return 0;
    }

    if (DRLG_GetActNoFromLevelId(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pPlayerRoom)) != 2)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    D2UnitStrc* pMonster = SUNIT_GetServerUnit(pGame, 1, pQuestData->tQuestDataEx.nLastKilledMonsterGUID);
    if (!pMonster)
    {
        return 0;
    }

    D2ActiveRoomStrc* pMonsterRoom = UNITS_GetRoom(pMonster);
    if (!pMonsterRoom)
    {
        return 0;
    }

    int bInRange = 0;
    if (pPlayerRoom == pMonsterRoom)
    {
        bInRange = 1;
    }
    else
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
#line 206 "D2Game\\src\\Quests\\a3q5.cpp"
        D2_ASSERT(pRoom);

        D2ActiveRoomStrc** ppRoomList;
        int nRooms;
        DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nRooms);
        for (unsigned int i = 0; i < nRooms; ++i)
        {
            if (ppRoomList[i] == pMonsterRoom)
            {
                bInRange = 1;
                break;
            }
        }
    }

    if (bInRange)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 21, QUESTRECORD_GetQuestState(pQuestFlags, 18, 0) ? 0 : 4);
        QUESTRECORD_SetQuestState(pQuestFlags, 21, 13);
    }

    return 0;
}
