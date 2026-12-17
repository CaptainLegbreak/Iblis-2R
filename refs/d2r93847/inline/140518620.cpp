// 0x0000000140518620  Source/D2Game/Quests/Quests.cpp
// Based on Iblis-Codex QUESTS_UpdatePlayerFlags (Source/D2Game/QUESTS/QUESTS.CPP): sends the player the quest flags of
// the game's difficulty (packet 0x28, kind 6) through 0x140479870.
struct D2UnitStrc;
struct D2ClientStrc;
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
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140479870(D2ClientStrc* pClient, unsigned char nHeader, unsigned char nUnitType, int nUnitGUID, D2BitBufferStrc* pQuestRecord, unsigned char nQuestFlags);   // 0x0000000140479870

// 0x0000000140518620
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    sub_0000000140479870(pClient, 0x28, 6, 0, pQuestFlags, 0);
}
