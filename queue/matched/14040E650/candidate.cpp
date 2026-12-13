#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD8 - 0x04];
    void* pUnkD8;                           // 0xD8
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
typedef void(*PartyCallback_000000014040E650)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
unsigned short sub_000000014037E960(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, unsigned short nPartyId, PartyCallback_000000014040E650 pfCallback, void* pArg);   // 0x000000014037E200
// iblis: differs this callback, 0x14040E580, is defined taking the party walk's argument and returning nothing
void sub_000000014040E580(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x000000014040E580

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}
void sub_00000001402CA880(D2BitBufferStrc* pQuestFlags, int nQuest);   // 0x00000001402CA880

// Quest 12: for a player in level 74 with neither of the first two states set, sets states 13, 1 and 0, updates
// the quest, sets states 8 and 7, then runs 0x14040E580 for every member of the player's party.
// 0x000000014040E650
int sub_000000014040E650(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom || pRoom->data->level->id != 74)
        return 0;
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 0);
    sub_00000001402CA880(pQuestFlags, 12);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 8);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 7);
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        unsigned short nPartyId = sub_000000014037E960(pPlayer->pUnkD8, pPlayer);
        if (nPartyId != 0xFFFF)
            sub_000000014037E200(pGame, nPartyId, sub_000000014040E580, nullptr);
    }
    return 0;
}
