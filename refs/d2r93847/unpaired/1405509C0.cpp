struct D2GameStrc { unsigned char pad0000[0x104]; unsigned char nDifficulty; };
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2PlayerDataStrc { unsigned char pad0000[0x40]; D2BitBufferStrc* pQuestRecord[3]; };
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc*); // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc*, int, int); // 0x0000000140325C50
void QUESTS_StatusCyclerEx(D2GameStrc*, D2UnitStrc*, unsigned char); // 0x0000000140517940
// 0x00000001405509C0
int ACT5Q5_UpdateWorldStoneChamberQuestStatus(D2GameStrc* pGame, D2UnitStrc* pPlayer, void*)
{
    D2BitBufferStrc* pQuestRecord = UNITS_GetPlayerData(pPlayer)->pQuestRecord[pGame->nDifficulty];
    if ((!QUESTRECORD_GetQuestState(pQuestRecord, 40, 0) && !QUESTRECORD_GetQuestState(pQuestRecord, 40, 15)) ||
        QUESTRECORD_GetQuestState(pQuestRecord, 40, 13) || QUESTRECORD_GetQuestState(pQuestRecord, 40, 14))
        QUESTS_StatusCyclerEx(pGame, pPlayer, 36);
    return 0;
}
