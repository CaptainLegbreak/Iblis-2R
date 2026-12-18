// a2q4.cpp: reads flag 13 of quest 12 in the player's quest record (result unused) and returns 0. Written from the
// disassembly.

struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x00000001405A4ED0
int sub_00000001405A4ED0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    QUESTRECORD_GetQuestState(UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty], 12, 13);
    return 0;
}
