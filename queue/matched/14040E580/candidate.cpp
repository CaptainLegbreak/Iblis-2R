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
struct D2UnitStrc;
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
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0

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

// Quest 12: for a player in a level of act value 1 with neither of the first two states set, sets states 13, 1
// and 0, updates the quest, then sets states 8 and 7.
// 0x000000014040E580
void sub_000000014040E580(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    int nLevelId = pRoom->data->level->id;
    if (!nLevelId)
        return;
    if (DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId) != 1)
        return;
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 0);
    sub_00000001402CA880(pQuestFlags, 12);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 8);
    QUESTRECORD_SetQuestState(pQuestFlags, 12, 7);
}
