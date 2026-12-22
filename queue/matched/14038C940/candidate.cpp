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

// Quest 38: for a player in a level of act value 4 whose quest has none of states 0, 14, 1 and 13 set,
// sets states 1 and 13 once quest 37 has its first or second state set.
// 0x000000014038C940
void sub_000000014038C940(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 38, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 38, 14)
        || QUESTRECORD_GetQuestState(pQuestFlags, 38, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 38, 13))
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    int nLevelId = pRoom->data->level->id;
    if (!nLevelId)
        return;
    if (DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId) != 4)
        return;
    if ((QUESTRECORD_GetQuestState(pQuestFlags, 37, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 37, 1))
        && !QUESTRECORD_GetQuestState(pQuestFlags, 38, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 38, 1))
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 38, 1);
        QUESTRECORD_SetQuestState(pQuestFlags, 38, 13);
    }
}
