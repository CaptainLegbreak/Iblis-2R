// 0x00000001405A6500  Source/D2Game/Quests/a2q6.cpp
// Based on Iblis-Codex ACT2Q6_UnitIterate_SetCustom1FlagForPartyMembers (Source/D2Game/QUESTS/a2q6.cpp): a player in
// Duriel's lair without the reward or flags 3 to 5 of the quest gets flag 5, then so do the players of his party.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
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

typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void sub_00000001405A1C90(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405A1C90

// 0x00000001405A6500
int ACT2Q6_UnitIterate_SetCustom1FlagForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_GetLevelIdFromRoom(pRoom) != 73)
    {
        return 0;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 0)
        || QUESTRECORD_GetQuestState(pQuestFlags, 14, 3)
        || QUESTRECORD_GetQuestState(pQuestFlags, 14, 4)
        || QUESTRECORD_GetQuestState(pQuestFlags, 14, 5))
    {
        return 0;
    }

    QUESTRECORD_SetQuestState(pQuestFlags, 14, 5);
    const unsigned short nPartyId = SUNIT_GetPartyId(pUnit);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, sub_00000001405A1C90, nullptr);
    }

    return 0;
}
