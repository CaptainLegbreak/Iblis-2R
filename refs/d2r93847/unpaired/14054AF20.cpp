// 0x000000014054AF20  Source/D2Game/Quests/a5q5.cpp
// Based on Iblis-Codex ACT5Q5_UnitIterate_SetPrimaryGoalDone (Source/D2Game/QUESTS/a5q5.cpp): a player of level
// 20 x (difficulty + 1) or more in act V who has not had the Rite of Passage reward gets it. D2R looks the act up
// through a D2RCore-redirected call that takes the data set.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
// Call redirected by D2RLoader to D2RCore; original callee unknown (1.14d's DRLG_GetActNoFromLevelId, with the data set).
unsigned char DRLG_GetActNoFromLevelId_Unknown(unsigned char nDataSet, int nLevelId);
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void sub_0000000140550C20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140550C20

// 0x000000014054AF20
void ACT5Q5_UnitIterate_SetPrimaryGoalDone(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 0x27, 0) || STATLIST_GetUnitBaseStat(pUnit, 12, 0) < 20 * (pGame->nDifficulty + 1))
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (!nLevelId || DRLG_GetActNoFromLevelId_Unknown(pGame->nDataSet, nLevelId) != 4)
    {
        return;
    }

    QUESTRECORD_SetQuestState(pQuestFlags, 0x27, 0);
    QUESTRECORD_SetQuestState(pQuestFlags, 0x27, 13);
    sub_0000000140550C20(pGame, pUnit);
}
